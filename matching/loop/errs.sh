#!/bin/bash
# usage: errs.sh 0xADDR : compile one generated body (even if excluded) and print its errors
cd "$(dirname "$0")/../../native_port"
/opt/homebrew/opt/llvm/bin/clang++ -std=c++17 -x c++ -fsyntax-only -w -I.. -Ilift -Ihost_compat -I/opt/homebrew/include lift/generated/$1.c 2>&1 | grep -E "error" | sed -E 's/.*generated\///' | cut -c1-220
