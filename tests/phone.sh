#!/usr/bin/env bash
# Run only on a fresh temporary GitHub-hosted Ubuntu runner.
set -euo pipefail
export PATH="$ANDROID_HOME/emulator:$ANDROID_HOME/platform-tools:$ANDROID_HOME/cmdline-tools/latest/bin:$PATH"
export ANDROID_USER_HOME="$HOME/.android"
export ANDROID_AVD_HOME="$ANDROID_USER_HOME/avd"
mkdir -p screenshots "$ANDROID_AVD_HOME"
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
trap 'tail -20 /tmp/rms-emulator.log; kill "$EMU" 2>/dev/null || true' EXIT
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
adb shell am start -W -n fi.haiko650.titanic1912/.Tour
shot(){
  adb exec-out screencap -p > "screenshots/$1.png"
  base64 -w 6800 "screenshots/$1.png" | sed "s/^/SCREEN $1 /"
}
sleep 24
shot exterior
adb shell input tap 227 906
sleep 9
shot deck
adb shell input tap 375 906
sleep 5
shot atlas
adb shell pidof fi.haiko650.titanic1912
adb logcat -d | grep -Ei 'WebGL|CONSOLE|FATAL EXCEPTION|crash.*titanic1912' | tail -25 || true
