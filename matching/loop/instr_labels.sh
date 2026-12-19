#!/bin/bash
# usage: instr.sh <worktree> <ghidra-hex>  — add lift_dbg_label stores after each label in generated/0x<g>.c
f=$1/native_port/lift/generated/0x$2.c
perl -pi -e 's/^(L_([0-9a-f]+):;)$/$1 lift_dbg_label = 0x$2;/' $f
grep -q 'volatile uint64_t lift_dbg_label' $f || perl -0pi -e 's/(#include[^\n]*\n)/$1extern "C" volatile uint64_t lift_dbg_label;\n/' $f
grep -q 'lift_dbg_label = 0' $1/native_port/lift/lift_asm_support.cpp || echo 'extern "C" volatile unsigned long long lift_dbg_label = 0;' >> $1/native_port/lift/lift_asm_support.cpp
grep -c 'lift_dbg_label = 0x' $f
