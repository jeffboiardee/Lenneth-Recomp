#!/bin/zsh
# Builds decomp_tool from decomp_tool.cpp plus the translated CDecompress bodies. Usage: build.sh <out binary>
set -e
here=${0:A:h}; repo=${here:h:h}; gen=$repo/native_port/lift/generated
out=${1:-$here/decomp_tool}
tmp=$(mktemp -d)
{
  sed '/^\/\/ BODIES$/,$d' $here/decomp_tool.cpp
  first=1
  for f in 0x4fec8c 0x4feda4 0x4ff468; do
    # Keep the file from its helpers to the end of the asm_ function (the first line that is just "}" after it).
    awk -v first=$first '
      /^#include/ {next}
      /^extern "C" (void lift_delete|uint64_t lift_x8_pass|uint64_t lift_sp_pass)/ {next}
      /^void lift_ostringstream_reset/ {next}
      !first && (/^typedef unsigned __int128 u128;/ || /^struct lift_x01/ || /^static uint64_t lift_tls/ || /^static inline /) {next}
      /^static lift_x01 asm_/ {inbody=1}
      {print}
      inbody && /^}$/ {exit}
    ' $gen/$f.c
    first=0
  done
  sed -n '/^\/\/ BODIES$/,$p' $here/decomp_tool.cpp | sed 1d
  cat $here/decomp_main.inc
} > $tmp/tool.cpp
clang++ -std=c++17 -O1 -w -o $out $tmp/tool.cpp -lz
rm -rf $tmp
echo "built $out"
