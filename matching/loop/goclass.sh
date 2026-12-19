#!/bin/bash
# usage: goclass.sh <tag> <Class> [<Class> ...] : lift every unlifted member of the classes (+ their callees, depth 3),
# then the same fix/settle/run steps as go.sh.
L="$(cd "$(dirname "$0")" && pwd)"; R=$(cd $L/../.. && pwd); cd $R; tag=$1; shift
python3 $L/classtargets.py analysis/${tag}_targets.tsv "$@"
$L/decomp.sh analysis/${tag}_targets.tsv analysis/${tag}_decomp | head -1
$L/walk.sh $tag analysis/${tag}_decomp ${DEPTH:-3} 2>&1 | grep -E "new targets" | tr '\n' ' '; echo
for d in analysis/${tag}_decomp analysis/${tag}_L*_decomp; do [ -d "$d" ] && python3 matching/lift_boot.py --incremental $d 2>&1 | grep -E "^incremental" | cut -c1-34; done
for f in $(cat analysis/${tag}_decomp/index.tsv analysis/${tag}_L*_decomp/index.tsv 2>/dev/null | awk -F'\t' '$1 ~ /^cri/ {print $3}'); do [ -f native_port/lift/generated/$f ] && mv native_port/lift/generated/$f analysis/cri_not_lifted/; done
python3 $L/fixdecls.py | cut -c1-200; python3 $L/fixlinkage.py | cut -c1-200; python3 $L/addregs.py | cut -c1-200; python3 $L/fixfloatbits.py
$L/retry.sh | cut -c1-200; $L/settle.sh 2>&1 | grep -E "excluded|settled|REFUSING|unhandled|could not" | cut -c1-400
$L/cycle.sh 2>&1 | head -${LINES_OUT:-6}; grep -E "LIFT-TRAP" $L/work/run.log | head -1
