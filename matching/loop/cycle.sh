#!/bin/bash
# usage: cycle.sh <decomp_dir>   (lift, rebuild, run; prints the failure head)
R=/Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5
S="$(cd "$(dirname "$0")" && pwd)/work"; mkdir -p "$S/run"; for l in libEGL libGLESv2; do [ -e "$S/run/$l.dylib" ] || ln -sf "${ANGLE_LIB_DIR:-/Users/jeff/angle-build/electron-angle/lib}/$l.dylib" "$S/run/$l.dylib"; done
cd $R && python3 matching/lift_boot.py --incremental $1 2>&1 | grep -E "^incremental|skipped:|error" | head
cd $R/native_port && cmake --build --preset macos-arm64 --target valkyrie_game --parallel > $S/build.log 2>&1 || { echo BUILD FAILED; grep -E "error:" $S/build.log | head -15; exit 1; }
cd $S/run && VALKYRIE_FRAMES=${FRAMES:-600} VALKYRIE_DUMP_PPM=$S/run/out.ppm timeout 180 $R/native_port/build/macos-arm64/valkyrie_game > $S/run.log 2>&1; echo rc=$?
grep -E "no host function|trap|TRAP|unimpl" $S/run.log | head -5
grep -E "^ *[0-9]+ +valkyrie_game" $S/run.log | sed -n 4,9p | cut -c1-150
grep -c "rendered$" $S/run.log
