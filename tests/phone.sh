#!/usr/bin/env bash
# Run only on a fresh temporary GitHub-hosted Ubuntu runner.
set -euo pipefail
export PATH="$ANDROID_HOME/emulator:$ANDROID_HOME/platform-tools:$ANDROID_HOME/cmdline-tools/latest/bin:$PATH"
export ANDROID_USER_HOME="$HOME/.android"
export ANDROID_AVD_HOME="$ANDROID_USER_HOME/avd"
mkdir -p screenshots "$ANDROID_AVD_HOME"
if [[ "${1:-}" != --native-core ]]; then
  javac -d /tmp tests/TourFrame.java
fi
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
emulator @rms-test -no-snapshot -no-boot-anim -no-audio -no-window -gpu lavapipe -skin 480x960 -memory 3072 -camera-back none -camera-front none >/tmp/rms-emulator.log 2>&1 &
EMU=$!
# An offline or crashed emulator can leave adb blocked indefinitely, including
# inside the exit handler. Keep the emulator log and preserve the original error.
phone_adb(){
  timeout -k 3s 28s adb "$@"
}
cleanup(){
  local status=$?
  set +e
  if [[ $status != 0 ]]; then
    tail -65 /tmp/rms-emulator.log
    timeout 6 adb devices -l
    if timeout 6 adb get-state 2>/dev/null | grep -qx device; then
      timeout 8 adb shell dumpsys activity exit-info fi.haiko650.titanic1912 | head -40
      timeout 8 adb logcat -d -b crash | tail -65
      timeout 8 adb shell dumpsys activity lastanr | head -38
      timeout 8 adb logcat -d | grep -Ei 'WebGL|CONSOLE|FATAL EXCEPTION|titanic1912|onRenderProcessGone|ANR in|Input dispatching timed out' | tail -70
    fi
    free -m
  else
    tail -20 /tmp/rms-emulator.log
  fi
  kill "$EMU" 2>/dev/null || true
  return "$status"
}
trap cleanup EXIT
adb start-server
for i in {1..55}; do
  kill -0 "$EMU"
  if phone_adb devices | grep -q '^emulator-'; then break; fi
  sleep 2
done
timeout 65 adb wait-for-device
for i in {1..120}; do
  if [[ "$(phone_adb shell getprop sys.boot_completed | tr -d '\r')" == 1 ]]; then break; fi
  sleep 2
done
if [[ "${1:-}" == --native-core ]]; then
  # On this fresh emulator run only the engine-independent C++ suite.
  # The ARM64 build is checked separately. Neither binary needs a Java host.
  native_dir=/data/local/tmp/titanic-core
  phone_adb shell getprop ro.product.cpu.abi | tr -d '\r' | grep -Fx x86_64
  phone_adb shell mkdir -p "$native_dir"
  phone_adb push Unreal/BuildData/test-x86_64 Unreal/BuildData/Motion.txt "$native_dir/"
  phone_adb shell chmod 755 "$native_dir/test-x86_64"
  phone_adb shell "$native_dir/test-x86_64" "$native_dir/Motion.txt" | tee /tmp/titanic-android-core.log
  grep -F 'matching movements, 43 stops' /tmp/titanic-android-core.log
  grep -F 'bridge outside lean=1 zoom=22' /tmp/titanic-android-core.log
  exit 0
fi
phone_adb shell wm size 480x960
phone_adb shell wm density 200
phone_adb shell input keyevent 82
phone_adb shell settings put global window_animation_scale 0
phone_adb shell settings put global transition_animation_scale 0
phone_adb shell settings put global animator_duration_scale 0
phone_adb install out/Titanic-1912.apk
# The launcher updates while the first Android profile is being provisioned.
# Handle only the launcher dialog in this disposable emulator. Never close an
# application failure dialog for the tour or ignore a missing focused window.
check_launcher(){
 local focus
 focus="$(phone_adb shell dumpsys window | grep mCurrentFocus || true)"
 printf '%s\n' "$focus"
 if grep -Fq 'Application Not Responding: com.google.android.apps.nexuslauncher' <<<"$focus"; then
   echo 'Closing the unresponsive emulator launcher'
   phone_adb shell input tap 174 535
   sleep 6
 fi
}
# Wait out Google Services provisioning on a completely new user profile.
sleep 62
check_launcher
phone_adb logcat -c
phone_adb shell am start -W -n fi.haiko650.titanic1912/.Tour
shot(){
  local file="screenshots/$1.png" attempt
  for attempt in 1 2 3 4; do
    kill -0 "$EMU"
    check_launcher
    if ! phone_adb exec-out screencap -p > "$file"; then
      echo "Could not capture $1, checking the emulator connection"
      kill -0 "$EMU"
      timeout 12 adb wait-for-device
      continue
    fi
    if phone_adb shell dumpsys window | grep mCurrentFocus | grep -E 'fi\.haiko650\.titanic1912/(fi\.haiko650\.titanic1912)?\.Tour' &&
       java -Djava.awt.headless=true -cp /tmp TourFrame "$file" "$1"; then
      base64 -w 6800 "$file" | sed "s/^/SCREEN $1 /"
      return 0
    fi
    sleep 6
  done
  if test -s "$file"; then base64 -w 6800 "$file" | sed "s/^/SCREEN failed-$1 /"; fi
  echo "Android did not reach $1"
  return 1
}
sleep 1
# Close the system tutorial as soon as it appears, before shader setup.
# Only tap a confirmed Android overlay, never a crash or ANR dialog.
dismiss_intro(){
  if phone_adb shell dumpsys window | grep mCurrentFocus | grep -F ImmersiveModeConfirmation; then
    phone_adb shell input tap 374 389
  fi
}
dismiss_intro
sleep 6
check_launcher
# During first boot Android can terminate clients when its Google font
# provider is replaced. Only retry this explicit system dependency event.
# Preserve the original log and fail normally on crashes or ANRs.
if ! phone_adb shell pidof fi.haiko650.titanic1912 &&
   phone_adb logcat -d -s ActivityManager:I | grep -E 'Killing [0-9]+:fi[.]haiko650[.]titanic1912/.*depends on provider com[.]google[.]android[.]gms/[.]fonts[.]provider[.]FontsProvider'; then
  sleep 15
  phone_adb shell am start -W -n fi.haiko650.titanic1912/.Tour
  sleep 1
  dismiss_intro
  sleep 6
fi
# A first-boot profile can take the foreground during the launch. Restore a
# live tour activity, retaining the original logcat buffer and crash checks.
if phone_adb shell dumpsys window | grep mCurrentFocus | grep -F 'com.google.android.apps.nexuslauncher/' && phone_adb shell pidof fi.haiko650.titanic1912; then
  phone_adb shell am start -W -n fi.haiko650.titanic1912/.Tour
  sleep 1
  dismiss_intro
  sleep 6
fi
dismiss_intro
sleep 48
shot exterior
phone_adb shell dumpsys window | grep mCurrentFocus || true
phone_adb shell input tap 227 889
sleep 14
shot deck
phone_adb shell input tap 375 889
sleep 9
shot atlas
# Select the exterior and interior entries independently on the boat deck.
tab="$(cat /tmp/tour-tab-y)"
phone_adb shell input tap 160 "$((tab+372))"
sleep 13
shot bridge-outside
phone_adb shell input tap 375 889
sleep 6
phone_adb shell input tap 160 "$((tab+286))"
sleep 13
shot bridge
phone_adb shell input tap 375 889
sleep 6
shot atlas
phone_adb shell input tap 160 "$(( $(cat /tmp/tour-tab-y) + 455 ))"
sleep 13
shot wireless
phone_adb shell input tap 375 889
sleep 6
shot atlas
# Use the centre of the active tab, excluding similarly coloured map pins.
phone_adb shell input tap 104 "$(cat /tmp/tour-tab-y)"
sleep 5
shot map-a
phone_adb shell input tap 160 "$(( $(cat /tmp/tour-tab-y) + 200 ))"
sleep 15
shot stairs
phone_adb shell pidof fi.haiko650.titanic1912
phone_adb logcat -d > /tmp/phone.log
grep -Ei 'WebGL|CONSOLE|FATAL EXCEPTION|crash.*titanic1912|ANR in|Input dispatching timed out' /tmp/phone.log | tail -30 || true
if grep -qE 'ANR in fi.haiko650.titanic1912|FATAL EXCEPTION' /tmp/phone.log; then
  echo 'The emulator detected an application failure'
  exit 1
fi
if cmp -s screenshots/bridge.png screenshots/wireless.png || cmp -s screenshots/exterior.png screenshots/deck.png || cmp -s screenshots/atlas.png screenshots/deck.png ||
   cmp -s screenshots/bridge.png screenshots/deck.png || cmp -s screenshots/bridge-outside.png screenshots/exterior.png; then
  echo 'Android screens did not change'
  exit 1
fi
