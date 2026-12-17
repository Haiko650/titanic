#!/usr/bin/env bash
# Run only on a fresh temporary GitHub-hosted Ubuntu runner.
set -euo pipefail
export PATH="$ANDROID_HOME/emulator:$ANDROID_HOME/platform-tools:$ANDROID_HOME/cmdline-tools/latest/bin:$PATH"
mkdir -p screenshots
if [[ -c /dev/kvm && ! -w /dev/kvm && "${GITHUB_ACTIONS:-}" == "true" ]]; then
  sudo setfacl -m "u:$(id -un):rw" /dev/kvm
fi
IMG='system-images;android-34;google_apis;x86_64'
sdkmanager --install "emulator" "$IMG" > /tmp/sdk-progress.log
echo no | avdmanager create avd --name rms-test --package "$IMG" --device pixel_5 --force
emulator @rms-test -no-snapshot -no-boot-anim -no-audio -no-window -gpu swiftshader_indirect -skin 480x960 -memory 3072 -camera-back none -camera-front none >/tmp/rms-emulator.log 2>&1 &
EMU=$!
trap 'tail -20 /tmp/rms-emulator.log; kill "$EMU" 2>/dev/null || true' EXIT
timeout 150 adb wait-for-device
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
