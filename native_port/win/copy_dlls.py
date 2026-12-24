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
    binary = todo.pop()
    text = subprocess.run([objdump, '-p', binary], capture_output=True, text=True, check=True).stdout
    names = re.findall(r'DLL Name: (\S+)', text)
    # sdl2-compat (MSYS2's SDL2 package now): loads SDL3.dll at run time, which no import shows.
    if 'SDL2' in os.path.basename(binary):
        with open(binary, 'rb') as f:
            if b'SDL3.dll' in f.read():
                names.append('SDL3.dll')
    for name in names:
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
