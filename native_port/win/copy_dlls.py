#!/usr/bin/env python3
"""Copies every non-system DLL a program needs (following their own imports) beside it, so it starts by double-click.

Usage: copy_dlls.py <program.exe> <llvm-objdump> <folder with DLLs>...
"""
import os
import re
import shutil
import subprocess
import sys

exe, objdump, folders = sys.argv[1], sys.argv[2], sys.argv[3:]
out = os.path.dirname(os.path.abspath(exe))
todo, seen = [exe], set()
while todo:
    text = subprocess.run([objdump, '-p', todo.pop()], capture_output=True, text=True, check=True).stdout
    for name in re.findall(r'DLL Name: (\S+)', text):
        if name.lower() in seen:
            continue
        seen.add(name.lower())
        for folder in folders:
            src = os.path.join(folder, name)
            if os.path.exists(src):  # Windows' own DLLs are in none of the folders
                dst = os.path.join(out, name)
                if not os.path.exists(dst) or os.path.getmtime(dst) != os.path.getmtime(src):
                    shutil.copy2(src, dst)
                todo.append(src)
                break
