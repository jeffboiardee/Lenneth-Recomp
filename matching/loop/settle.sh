#!/bin/bash
# Excludes generated bodies that fail to compile (into native_port/lift/excluded_pending.txt) and traps the
# symbols that then go undefined, until valkyrie_game links. Prints what it excluded and trapped.
R=/Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5
W=$R/matching/loop/work; cd $R/native_port
cmake --preset macos-arm64 -S . >/dev/null 2>&1
for i in $(seq 1 30); do
  if cmake --build --preset macos-arm64 --target valkyrie_game --parallel -- -k 0 > $W/build.log 2>&1; then echo "settled: builds (round $i)"; exit 0; fi
  bad=$(grep "error:" $W/build.log | grep -oE "lift/generated/0x[0-9a-f]+\.c" | sed -E 's/.*\/(0x[0-9a-f]+)\.c/\1/' | sort -u)
  for b in $bad; do if [ "$(stat -f %Sm -t %Y%m%d lift/generated/$b.c)" -lt "${SETTLE_SINCE:-20261218}" ]; then echo "REFUSING to exclude pre-existing body $b (it compiled before; a header change broke it):"; $R/matching/loop/errs.sh $b; exit 1; fi; done
  if [ -n "$bad" ]; then echo "$bad" >> lift/excluded_pending.txt; echo "excluded: $(echo $bad | tr '\n' ' ')"; cmake --preset macos-arm64 -S . >/dev/null 2>&1; continue; fi
  if grep -q "Undefined symbols" $W/build.log; then
    out=$(python3 $R/matching/loop/restoretemplates.py); echo "$out"
    if ! echo "$out" | grep -q "templates: \[\]"; then continue; fi
  fi
  if grep -qE "Undefined symbols|duplicate symbol" $W/build.log; then python3 $R/matching/loop/addtraps.py; continue; fi
  echo "unhandled build failure:"; grep -E "error" $W/build.log | head -5; exit 1
done
