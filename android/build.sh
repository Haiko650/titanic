#!/usr/bin/env bash
# Build the embedded offline tour without any external Java libraries.
set -euo pipefail
cd "$(dirname "$0")/.."
SDK="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-}}"
if [[ ! -d "$SDK/platforms" ]]; then echo "Set ANDROID_HOME to the Android SDK"; exit 1; fi
BUILD="$(find "$SDK/build-tools" -mindepth 1 -maxdepth 1 -type d | sort -V | tail -1)"
PLATFORM="$(find "$SDK/platforms" -name android.jar | sort -V | tail -1)"
TEMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TEMP_DIR"' EXIT
mkdir -p "$TEMP_DIR/assets" "$TEMP_DIR/classes" out
cp index.html "$TEMP_DIR/assets/"
"$BUILD/aapt2" compile --dir android/res -o "$TEMP_DIR/res.zip"
"$BUILD/aapt2" link -I "$PLATFORM" --manifest android/AndroidManifest.xml -A "$TEMP_DIR/assets" "$TEMP_DIR/res.zip" -o "$TEMP_DIR/app.apk"
javac -encoding UTF-8 -source 8 -target 8 -bootclasspath "$PLATFORM" -d "$TEMP_DIR/classes" android/Tour.java
"$BUILD/d8" --min-api 26 --lib "$PLATFORM" --output "$TEMP_DIR" "$TEMP_DIR"/classes/fi/haiko650/titanic1912/*.class
(cd "$TEMP_DIR" && zip -q app.apk classes.dex)
"$BUILD/zipalign" -f 4 "$TEMP_DIR/app.apk" "$TEMP_DIR/aligned.apk"
# A one-off development certificate is only used for this test build.
export TESTPASS="$(openssl rand -hex 18)"
keytool -genkeypair -keystore "$TEMP_DIR/demo.p12" -storetype PKCS12 -storepass:env TESTPASS -keypass:env TESTPASS -alias tour -keyalg RSA -keysize 2048 -validity 3650 -dname "CN=Titanic 1912 Test"
"$BUILD/apksigner" sign --ks "$TEMP_DIR/demo.p12" --ks-pass env:TESTPASS --out out/Titanic-1912.apk "$TEMP_DIR/aligned.apk"
"$BUILD/apksigner" verify --verbose out/Titanic-1912.apk
"$BUILD/aapt" dump badging out/Titanic-1912.apk | head -n 12 || true
unzip -p out/Titanic-1912.apk assets/index.html | cmp - index.html
sha256sum out/Titanic-1912.apk
