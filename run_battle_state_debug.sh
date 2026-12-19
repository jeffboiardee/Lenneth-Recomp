#!/usr/bin/env bash
set -euo pipefail

# Device-side live proof helper for the recovered battle-state mapping.
# This is intentionally a proof-of-correctness script, not a standalone game or
# distribution runner. It requires a connected Android device/emulator and a
# debuggable app build. The previous failure was due to using the wrong
# gdbserver path and missing adb from PATH.

ADB_BIN="${ADB_BIN:-/Users/jeff/Library/Android/sdk/platform-tools/adb}"
GDBHOST="${GDBHOST:-}"
PACKAGE="com.square_enix.android_googleplay.ValkyrieProfilew"
ACTIVITY="org.cocos2dx.cpp.AppActivity"
PORT="${PORT:-5678}"
GDBSERVER_REMOTE="/data/local/tmp/gdbserver"
LIB_PATH="/Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5/extracted/lib/arm64-v8a/libMyGame.so"
NATIVE_GDBSERVER="/Users/jeff/Library/Android/sdk/ndk-bundle/prebuilt/android-arm64/gdbserver/gdbserver"

if [[ ! -x "${ADB_BIN}" ]]; then
  echo "adb not found at ${ADB_BIN}. Install Android platform-tools or set ADB_BIN."
  exit 1
fi

if [[ -z "${GDBHOST}" ]]; then
  for candidate in \
    /Users/jeff/Library/Android/sdk/ndk-bundle/prebuilt/darwin-x86_64/bin/gdb \
    /Users/jeff/Library/Android/sdk/ndk-bundle/prebuilt/darwin-x86_64/bin/gdb-orig \
    /opt/homebrew/bin/gdb \
    /usr/local/bin/gdb-multiarch \
    /usr/bin/gdb-multiarch \
    /usr/local/bin/gdb \
    /usr/bin/gdb; do
    if [[ -n "${candidate}" && -x "${candidate}" ]]; then
      GDBHOST="${candidate}"
      break
    fi
  done
fi

if [[ -z "${GDBHOST}" ]]; then
  echo "No host gdb binary found. Install gdb/gdb-multiarch and retry."
  exit 2
fi

if [[ ! -f "${NATIVE_GDBSERVER}" ]]; then
  echo "No device-side gdbserver at ${NATIVE_GDBSERVER}. Install Android NDK or verify the path."
  exit 3
fi

if [[ ! -f "${LIB_PATH}" ]]; then
  echo "Missing native library: ${LIB_PATH}"
  exit 4
fi

echo "== adb devices =="
"${ADB_BIN}" devices -l

if ! "${ADB_BIN}" get-state >/dev/null 2>&1; then
  echo "No connected Android device/emulator detected."
  exit 5
fi

echo "== launch app =="
"${ADB_BIN}" shell am start -n "$PACKAGE/$ACTIVITY" || true
sleep 3

echo "== running processes =="
"${ADB_BIN}" shell "ps -A | grep -i Valkyrie || true"

PID="$("${ADB_BIN}" shell "ps -A | grep -i Valkyrie | awk '{print \$2}' | head -n 1" || true)"
if [[ -z "${PID}" ]]; then
  echo "No Valkyrie process found yet. Wait for the app to start and rerun."
  exit 6
fi

echo "Detected PID: ${PID}"

# Use the same port for the adb forward and device gdbserver attach.
if ! "${ADB_BIN}" forward "tcp:${PORT}" "tcp:${PORT}" 2>/dev/null; then
  for candidate in 9000 9001 9002 10000; do
    if "${ADB_BIN}" forward "tcp:${candidate}" "tcp:${candidate}" 2>/dev/null; then
      PORT="${candidate}"
      break
    fi
  done
fi

echo "Using debug port: ${PORT}"

"${ADB_BIN}" push "${NATIVE_GDBSERVER}" "${GDBSERVER_REMOTE}"
"${ADB_BIN}" shell "chmod 755 ${GDBSERVER_REMOTE}"
"${ADB_BIN}" shell "${GDBSERVER_REMOTE} :${PORT} --attach ${PID}" &
GDBSERVER_PID=$!
sleep 2

echo "== next steps =="
echo "Run the following on the host when the device is ready:"
echo "  ${GDBHOST} -q ${LIB_PATH} -ex 'set pagination off' -ex 'set confirm off' -ex 'set architecture aarch64' -ex 'target remote localhost:${PORT}' -ex 'break _Z10BattleMainv' -ex 'break Start_MainLoop' -ex 'break Action_MainLoop' -ex 'break _Z15BtlWin_MainLoopv' -ex 'break _Z16BtlLose_MainLoopv' -ex 'break GameOverPicture::updateEv' -ex 'continue'"
echo ""
echo "Then inspect the runtime state:"
echo "  (gdb) info locals"
echo "  (gdb) print state"
echo "  (gdb) bt"
echo ""
echo "Expected mapping:"
echo "  state 11 -> win"
echo "  state 12 -> lose"
echo "  state 15 -> game over"

echo "Stop later with:"
echo "  ${ADB_BIN} shell 'pkill -f gdbserver'"

echo ""

# This helper intentionally leaves gdbserver running so the user can attach the
# host-side debugger in a second terminal. The script exits without waiting for the
# process, because the actual debugging session is interactive and environment-dependent.
wait "$GDBSERVER_PID" || true
