#!/bin/bash
# usage: go.sh <tag> <ghidra_addr> [<ghidra_addr>...] : decompile+walk+lift the function, auto-fix declarations/linkage, re-include
# pending bodies that now compile, exclude/trap what still fails (settle), rebuild and run. Prints the next stop.
L="$(cd "$(dirname "$0")" && pwd)"; R=$(cd $L/../.. && pwd); cd $R
T=$1; shift; { printf 'name\tentry\n'; i=0; for a in "$@"; do printf 'root_%s_%d\t%s\n' $T $i $a; i=$((i+1)); done; } > analysis/${T}_targets.tsv; set -- $T
$L/decomp.sh analysis/$1_targets.tsv analysis/$1_decomp > /dev/null
$L/walk.sh $1 analysis/$1_decomp ${DEPTH:-8} 2>&1 | grep -E "new targets" | tr '\n' ' '; echo
for d in analysis/$1_decomp analysis/$1_L*_decomp; do [ -d "$d" ] && python3 matching/lift_boot.py --incremental $d 2>&1 | grep -E "^incremental" | cut -c1-34; done
for f in $(cat analysis/$1_decomp/index.tsv analysis/$1_L*_decomp/index.tsv 2>/dev/null | awk -F'\t' '$1 ~ /^cri/ {print $3}'); do [ -f native_port/lift/generated/$f ] && mv native_port/lift/generated/$f analysis/cri_not_lifted/; done
python3 $L/fixdecls.py | cut -c1-200; python3 $L/fixlinkage.py | cut -c1-200; python3 $L/addregs.py | cut -c1-200; python3 $L/fixfloatbits.py
$L/retry.sh | cut -c1-200; $L/settle.sh 2>&1 | grep -E "excluded|settled|REFUSING|unhandled|could not" | cut -c1-300
$L/cycle.sh 2>&1 | head -${LINES_OUT:-6}; grep -E "LIFT-TRAP" $L/work/run.log | head -1
