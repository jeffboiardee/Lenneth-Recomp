#!/usr/bin/env python3
"""Name the virtual function at each vtable offset.

usage: vtslot.py <vtable vaddr or class name> <offset>...

The vtable vaddr is the address point (the value stored in an object's vptr, i.e. _ZTV symbol + 0x10).
A class name such as ss::CustomSprite or cocos2d::Sprite is looked up as _ZTV... in analysis/elf_symbols.txt.
With no offsets, every slot of the vtable is listed until the first non-function entry.
Reads analysis/relocs_all.txt (readelf -r of libMyGame.so) and demangles with llvm-cxxfilt.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
CXXFILT = '/opt/homebrew/opt/llvm/bin/llvm-cxxfilt'


def load_relocs():
    relocs = {}
    rx = re.compile(r'^([0-9a-f]{16})\s+[0-9a-f]+\s+(R_AARCH64_\w+)\s+(.*)$')
    with open(os.path.join(ROOT, 'analysis', 'relocs_all.txt')) as f:
        for line in f:
            m = rx.match(line)
            if not m:
                continue
            off = int(m.group(1), 16)
            rest = m.group(3).split()
            if m.group(2) == 'R_AARCH64_RELATIVE':
                relocs[off] = (int(rest[0], 16), None)
            elif m.group(2) == 'R_AARCH64_ABS64' and len(rest) >= 2:
                relocs[off] = (int(rest[0], 16), rest[1])
    return relocs


def load_symbols():
    by_addr, by_name = {}, {}
    with open(os.path.join(ROOT, 'analysis', 'elf_symbols.txt')) as f:
        for line in f:
            parts = line.split()
            if len(parts) >= 8 and parts[3] in ('FUNC', 'OBJECT'):
                try:
                    a = int(parts[1], 16)
                except ValueError:
                    continue
                by_addr.setdefault(a, parts[7])
                by_name[parts[7]] = a
    return by_addr, by_name


def mangle_vtable(name):
    parts = name.split('::')
    body = ''.join(f'{len(p)}{p}' for p in parts)
    return f'_ZTVN{body}E' if len(parts) > 1 else f'_ZTV{body}'


def demangle(names):
    if not names:
        return []
    out = subprocess.run([CXXFILT], input='\n'.join(names), capture_output=True, text=True).stdout.splitlines()
    return out


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    relocs = load_relocs()
    by_addr, by_name = load_symbols()
    target = sys.argv[1]
    if re.fullmatch(r'(0x)?[0-9a-fA-F]+', target):
        vt = int(target, 16)
    else:
        sym = mangle_vtable(target)
        if sym not in by_name:
            sys.exit(f'no vtable symbol {sym}')
        vt = by_name[sym] + 0x10
    offs = [int(o, 16) for o in sys.argv[2:]]
    if not offs:
        o = 0
        while vt + o in relocs:
            offs.append(o)
            o += 8
    rows = []
    for o in offs:
        r = relocs.get(vt + o)
        if r is None:
            rows.append((o, None, '(no relocation)'))
            continue
        addr, sym = r
        rows.append((o, addr, sym or by_addr.get(addr, '?')))
    names = demangle([r[2] for r in rows])
    for (o, addr, _), n in zip(rows, names):
        a = f'{addr:#x}' if addr is not None else '-'
        print(f'+{o:#05x}  {a:>10}  {n}')


if __name__ == '__main__':
    main()
