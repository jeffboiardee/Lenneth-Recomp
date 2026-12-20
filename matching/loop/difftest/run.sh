#!/bin/zsh
# usage: run.sh <scratch dir>; prints MISMATCH/FLAGS/MEM lines and "total bad N" (arm64 host only)
set -e
D=${1:?scratch dir}; H=${0:A:h}
export PATH=/opt/homebrew/bin:/opt/homebrew/opt/llvm/bin:$PATH
mkdir -p $D && python3 $H/gen.py $D
for c in 0 1 2 3 4 5 6 7 8 9; do clang++ -std=c++17 -O1 -c $D/chunk_$c.cpp -o $D/chunk_$c.o & done; wait
clang++ -std=c++17 -O1 $H/main.cpp $D/chunk_*.o -o $D/difft && $D/difft
