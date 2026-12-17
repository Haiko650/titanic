#!/usr/bin/env bash
# Run only on a fresh temporary GitHub-hosted Ubuntu runner.
set -euo pipefail
export PATH="$ANDROID_HOME/emulator:$ANDROID_HOME/platform-tools:$ANDROID_HOME/cmdline-tools/latest/bin:$PATH"
export ANDROID_USER_HOME="$HOME/.android"
export ANDROID_AVD_HOME="$ANDROID_USER_HOME/avd"
mkdir -p screenshots "$ANDROID_AVD_HOME"
javac -d /tmp tests/TourFrame.java
if [[ -c /dev/kvm && ! -w /dev/kvm && "${GITHUB_ACTIONS:-}" == "true" ]]; then
  sudo setfacl -m "u:$(id -un):rw" /dev/kvm
fi
IMG='system-images;android-34;google_apis;x86_64'
sdkmanager --install "emulator" "$IMG" > /tmp/sdk-progress.log
echo no | avdmanager create avd --name rms-test --package "$IMG" --device pixel_5 --force --path "$ANDROID_AVD_HOME/rms-test.avd"
if [[ ! -f "$ANDROID_AVD_HOME/rms-test.ini" ]]; then
  INI="$(find "$HOME" -type f -name rms-test.ini -print -quit)"
  if [[ -f "$INI" ]]; then
    export ANDROID_AVD_HOME="$(dirname "$INI")"
  else
    printf "avd.ini.encoding=UTF-8\npath=%s\ntarget=android-34\n" "$ANDROID_AVD_HOME/rms-test.avd" > "$ANDROID_AVD_HOME/rms-test.ini"
  fi
fi
emulator -list-avds
test -s "$ANDROID_AVD_HOME/rms-test.ini"
emulator @rms-test -no-snapshot -no-boot-anim -no-audio -no-window -gpu swiftshader_indirect -skin 480x960 -memory 3072 -camera-back none -camera-front none >/tmp/rms-emulator.log 2>&1 &
EMU=$!
cleanup(){
  local status=$?
  if [[ $status != 0 ]]; then
    adb shell dumpsys activity exit-info fi.haiko650.titanic1912 | head -40 || true
    adb logcat -d -b crash | tail -65 || true
    adb logcat -d | grep -Ei 'WebGL|CONSOLE|FATAL EXCEPTION|titanic1912|onRenderProcessGone|ANR in|Input dispatching timed out' | tail -70 || true
  fi
  tail -20 /tmp/rms-emulator.log
  kill "$EMU" 2>/dev/null || true
}
trap cleanup EXIT
adb start-server
for i in {1..55}; do
  kill -0 "$EMU"
  if adb devices | grep -q '^emulator-'; then break; fi
  sleep 2
done
timeout 65 adb wait-for-device
for i in {1..120}; do
  if [[ "$(adb shell getprop sys.boot_completed | tr -d '\r')" == 1 ]]; then break; fi
  sleep 2
done
adb shell wm size 480x960
adb shell wm density 200
adb shell input keyevent 82
adb shell settings put global window_animation_scale 0
adb shell settings put global transition_animation_scale 0
adb shell settings put global animator_duration_scale 0
adb install out/Titanic-1912.apk
# The launcher updates while the first Android profile is being provisioned.
# Handle only the launcher dialog in this disposable emulator. Never close an
# application failure dialog for the tour or ignore a missing focused window.
check_launcher(){
 local focus
 focus="$(adb shell dumpsys window | grep mCurrentFocus || true)"
 printf '%s\n' "$focus"
 if grep -Fq 'Application Not Responding: com.google.android.apps.nexuslauncher' <<<"$focus"; then
   echo 'Closing the unresponsive emulator launcher'
   adb shell input tap 174 535
   sleep 6
 fi
}
sleep 32
check_launcher
adb logcat -c
adb shell am start -W -n fi.haiko650.titanic1912/.Tour
shot(){
  local file="screenshots/$1.png" attempt
  for attempt in 1 2 3 4; do
    check_launcher
    adb exec-out screencap -p > "$file"
    if adb shell dumpsys window | grep mCurrentFocus | grep -E 'fi\.haiko650\.titanic1912/(fi\.haiko650\.titanic1912)?\.Tour' &&
       java -Djava.awt.headless=true -cp /tmp TourFrame "$file" "$1"; then
      base64 -w 6800 "$file" | sed "s/^/SCREEN $1 /"
      return 0
    fi
    sleep 6
  done
  base64 -w 6800 "$file" | sed "s/^/SCREEN failed-$1 /"
  echo "Android did not reach $1"
  return 1
}
sleep 7
check_launcher
# A first-boot profile can take the foreground during the launch. Restore a
# live tour activity, retaining the original logcat buffer and crash checks.
if adb shell dumpsys window | grep mCurrentFocus | grep -F 'com.google.android.apps.nexuslauncher/' && adb shell pidof fi.haiko650.titanic1912; then
  adb shell am start -W -n fi.haiko650.titanic1912/.Tour
  sleep 7
fi
# Dismiss the initial Android tutorial in this new phone profile.
adb shell input tap 374 389
sleep 41
shot exterior
adb shell dumpsys window | grep mCurrentFocus || true
adb shell input tap 227 889
sleep 14
shot deck
adb shell input tap 375 889
sleep 9
shot atlas
# Use the centre of the active tab, excluding similarly coloured map pins.
adb shell input tap 104 "$(cat /tmp/tour-tab-y)"
sleep 5
shot map-a
adb shell input tap 160 "$(( $(cat /tmp/tour-tab-y) + 200 ))"
sleep 15
shot stairs
adb shell pidof fi.haiko650.titanic1912
adb logcat -d > /tmp/phone.log
grep -Ei 'WebGL|CONSOLE|FATAL EXCEPTION|crash.*titanic1912|ANR in|Input dispatching timed out' /tmp/phone.log | tail -30 || true
if grep -qE 'ANR in fi.haiko650.titanic1912|FATAL EXCEPTION' /tmp/phone.log; then
  echo 'The emulator detected an application failure'
  exit 1
fi
if cmp -s screenshots/exterior.png screenshots/deck.png || cmp -s screenshots/atlas.png screenshots/deck.png; then
  echo 'Android screens did not change'
  exit 1
fi
