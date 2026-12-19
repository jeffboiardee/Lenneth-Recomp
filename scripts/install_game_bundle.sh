#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]:-$0}")" 2>/dev/null && pwd)"
PROJECT_ROOT="${PROJECT_ROOT:-$PWD}"
if [ -d "$PROJECT_ROOT/raw_apk" ] && [ -d "$PROJECT_ROOT/raw_obb" ]; then
  :
elif [ -d "$SCRIPT_DIR/../raw_apk" ] && [ -d "$SCRIPT_DIR/../raw_obb" ]; then
  PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
else
  echo "Could not locate project root from $PWD or $SCRIPT_DIR" >&2
  exit 1
fi

SDK_ROOT="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-$HOME/Library/Android/sdk}}"
ADB_BIN="$SDK_ROOT/platform-tools/adb"
if [ ! -x "$ADB_BIN" ]; then
  echo "ADB not found at $SDK_ROOT/platform-tools/adb" >&2
  exit 1
fi

SERIAL="${ADB_SERIAL:-emulator-5554}"
PKG="${PACKAGE_NAME:-com.square_enix.android_googleplay.ValkyrieProfilew}"
ACT="${ACTIVITY:-org.cocos2dx.cpp.AppActivity}"
APK_DIR="${APK_DIR:-$PROJECT_ROOT/raw_apk}"
OBB_DIR="${OBB_DIR:-$PROJECT_ROOT/raw_obb}"

if [ ! -d "$APK_DIR" ]; then
  echo "APK directory not found: $APK_DIR" >&2
  exit 1
fi

APK_FILES=()
for apk in "$APK_DIR"/*.apk; do
  [ -e "$apk" ] || continue
  APK_FILES+=("$apk")
done
if [ "${#APK_FILES[@]}" -eq 0 ]; then
  echo "No APK files found in $APK_DIR" >&2
  exit 1
fi

OBB_FILES=()
for obb in "$OBB_DIR"/*.obb "$OBB_DIR"/*/*.obb; do
  [ -e "$obb" ] || continue
  OBB_FILES+=("$obb")
done

echo "Installing APK bundle for $PKG on $SERIAL (existing save data is kept)"
"$ADB_BIN" -s "$SERIAL" install-multiple -r "${APK_FILES[@]}"

TARGET_OBB_DIR="/sdcard/Android/obb/$PKG"
if [ "${#OBB_FILES[@]}" -gt 0 ]; then
  "$ADB_BIN" -s "$SERIAL" shell "mkdir -p '$TARGET_OBB_DIR'"
  for obb in "${OBB_FILES[@]}"; do
    "$ADB_BIN" -s "$SERIAL" push "$obb" "$TARGET_OBB_DIR/"
  done
else
  echo "No .obb files in $OBB_DIR; installing APK-only (split APK) bundle. No expansion payload pushed." >&2
fi

"$ADB_BIN" -s "$SERIAL" shell "am start -n '$PKG/$ACT'"

echo "Started $PKG on $SERIAL"
if [ "${#OBB_FILES[@]}" -gt 0 ]; then
  echo "OBB payload pushed to $TARGET_OBB_DIR. If the game still stalls, check that the .obb file is the correct main.*.$PKG.obb payload."
fi
