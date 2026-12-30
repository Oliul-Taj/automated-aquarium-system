#!/usr/bin/env bash
# Downloads the legacy Blynk 0.6.1 libraries (Blynk and BlynkESP8266_Lib) into lib/.
# They are no longer in the PlatformIO registry, which only has Blynk 1.x.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
URL="https://github.com/blynkkk/blynk-library/releases/download/v0.6.1/Blynk_Release_v0.6.1.zip"
TMP="$(mktemp -d)"
trap 'rm -rf -- "$TMP"' EXIT
curl -fsSL -o "$TMP/blynk.zip" "$URL"
unzip -q "$TMP/blynk.zip" -d "$TMP/x"
mkdir -p "$ROOT/lib"
rm -rf "$ROOT/lib/Blynk" "$ROOT/lib/BlynkESP8266_Lib"
cp -r "$TMP/x/libraries/Blynk" "$ROOT/lib/Blynk"
cp -r "$TMP/x/libraries/BlynkESP8266_Lib" "$ROOT/lib/BlynkESP8266_Lib"
echo "Legacy Blynk 0.6.1 libraries placed in lib/"
