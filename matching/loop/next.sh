#!/bin/bash
# usage: next.sh <tag> <ghidra_addr> : decompile + closure walk + lift + build + run
S="$(cd "$(dirname "$0")" && pwd)/work"; mkdir -p "$S/run"
cd /Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5
printf 'name\tentry\nroot_%s\t%s\n' $1 $2 > analysis/$1_targets.tsv
$(dirname "$0")/decomp.sh analysis/$1_targets.tsv analysis/$1_decomp | head -1
$(dirname "$0")/walk.sh $1 analysis/$1_decomp 10 2>&1 | grep -E "new targets" | tr '\n' ' '; echo
for d in analysis/$1_decomp analysis/$1_L*_decomp; do [ -d $d ] && python3 matching/lift_boot.py --incremental $d 2>&1 | grep -E "^incremental" | cut -c1-40; done
cat analysis/$1_decomp/index.tsv analysis/$1_L*_decomp/index.tsv 2>/dev/null | awk -F'\t' '$4=="ok"{print $1}' | tr '\n' ' '; echo
# move cri* bodies out of the build
for f in $(cat analysis/$1_decomp/index.tsv analysis/$1_L*_decomp/index.tsv 2>/dev/null | awk -F'\t' '$1 ~ /^cri/ {print $3}'); do [ -f native_port/lift/generated/$f ] && mv native_port/lift/generated/$f analysis/cri_not_lifted/; done
$(dirname "$0")/cycle.sh 2>&1 | head -${LINES_OUT:-14}
