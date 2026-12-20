#!/bin/bash
# Build valkyrie_game and run it in a window.
#
#   ./play.sh               build, then open the game window
#   ./play.sh --no-build    skip the build and run the last build
#   ./play.sh --build-only  build without running
#   ./play.sh --aspect 21:9 picture shape for this run: auto, 4:3, 16:10, 16:9, 21:9 or 32:9
#   ./play.sh --resolution 1440  internal resolution for this run (height of the 16:9 picture, 720-2160; default 1080)
#   ./play.sh --headless    run without a window (600 frames, writes matching/loop/work/run/out.ppm)
#
# Extra environment variables pass through, e.g. VALKYRIE_INPUT="700:tap:720,408" ./play.sh
# In the window: mouse = touch, Escape = BACK, close the window to quit.
# F11 = fullscreen, F10 (or Cmd+Ctrl+A) = choose the aspect ratio for the next start (saved).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
RUN_DIR="$ROOT/matching/loop/work/run"
BIN="$ROOT/native_port/build/macos-arm64/valkyrie_game"
ANGLE_DIR="${ANGLE_LIB_DIR:-/Users/jeff/angle-build/electron-angle/lib}"

build=1
run=1
headless=0
while [ $# -gt 0 ]; do
    arg="$1"
    shift
    case "$arg" in
        --aspect)
            [ $# -gt 0 ] || { echo "--aspect needs a value, e.g. 21:9" >&2; exit 2; }
            export VALKYRIE_ASPECT="$1"
            shift ;;
        --aspect=*) export VALKYRIE_ASPECT="${arg#--aspect=}" ;;
        --resolution)
            [ $# -gt 0 ] || { echo "--resolution needs a value, e.g. 1080" >&2; exit 2; }
            export VALKYRIE_RESOLUTION="$1"
            shift ;;
        --resolution=*) export VALKYRIE_RESOLUTION="${arg#--resolution=}" ;;
        --no-build) build=0 ;;
        --build-only) run=0 ;;
        --headless) headless=1 ;;
        -h|--help) sed -n 2,14p "$0"; exit 0 ;;
        *) echo "unknown option: $arg (see --help)" >&2; exit 2 ;;
    esac
done

if [ "$build" = 1 ]; then
    echo "building valkyrie_game..."
    log="$ROOT/matching/loop/work/build.log"
    mkdir -p "$(dirname "$log")"
    if ! (cd "$ROOT/native_port" && cmake --build --preset macos-arm64 --target valkyrie_game --parallel) > "$log" 2>&1; then
        echo "BUILD FAILED (full log: $log)" >&2
        grep -E "error:|Undefined symbols" -A2 "$log" | head -20 >&2
        exit 1
    fi
    echo "build ok"
fi

[ "$run" = 1 ] || exit 0

# The game loads ANGLE's libEGL/libGLESv2 from its working directory.
mkdir -p "$RUN_DIR"
for lib in libEGL libGLESv2; do
    [ -e "$RUN_DIR/$lib.dylib" ] || ln -sf "$ANGLE_DIR/$lib.dylib" "$RUN_DIR/$lib.dylib"
done

cd "$RUN_DIR"
if [ "$headless" = 1 ]; then
    VALKYRIE_FRAMES="${VALKYRIE_FRAMES:-600}" VALKYRIE_DUMP_PPM="${VALKYRIE_DUMP_PPM:-$RUN_DIR/out.ppm}" exec "$BIN"
else
    exec "$BIN" --window
fi
