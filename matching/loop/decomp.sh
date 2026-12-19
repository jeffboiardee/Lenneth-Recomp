#!/bin/bash
# usage: decomp.sh <targets.tsv> <outdir>   (paths relative to project root)
cd /Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5
/opt/homebrew/Cellar/ghidra/12.2/libexec/support/analyzeHeadless analysis/ghidra_project libMyGame -process libMyGame.so -noanalysis -scriptPath matching -postScript GhidraDecompileBoot.java $1 $2 > ${2}.log 2>&1
grep "GhidraDecompileBoot.java>" ${2}.log; cut -f1,4 $2/index.tsv | column -t
