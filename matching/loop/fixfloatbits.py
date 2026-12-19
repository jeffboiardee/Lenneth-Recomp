#!/usr/bin/env python3
"""Rewrite Ghidra float *bit views* of integer register pairs into explicit bit reinterpretation.

Ghidra prints both an int->float conversion (scvtf/ucvtf) and a reinterpretation of raw register bits as `(float)x`.
The second kind appears when a Vec2/Size/scale pair is kept packed in one 64-bit variable (typed undefined8/ulong)
or a raw 32-bit value is typed undefined4. Compiled as C++, `(float)x` converts by value, which turns the stored
IEEE bits into a huge or denormal number. Rules (applied to native_port/lift/generated/*.c, or the files given):

  (float)((ulong)E >> 0x20)      -> lift_f32hi((uint64_t)(E))
  (float)(V >> 0x20)             -> lift_f32hi((uint64_t)(V))           V declared undefined8/ulong
  (float)V                       -> lift_f32lo((uint64_t)(V))           V declared undefined8/ulong/undefined4
  (float)*(undefined8 *)(...)    -> lift_f32lo(*(undefined8 *)(...))    also ulong / undefined4 pointers

`(float)iVar` / `(float)uVar` with an int/uint type stay conversions. lift_f32lo/hi live in ghidra_shim.h.
usage: fixfloatbits.py [--dry] [files...]
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
BITS_TYPES = {'undefined8', 'ulong', 'uint64_t', 'undefined4'}
DECL = re.compile(r'^\s*(undefined8|ulong|uint64_t|undefined4)\s*&?\s*(\w+)\s*(?:=|;)', re.M)


def match_paren(s, i):
    """s[i] == '(' -> index of the matching ')'."""
    depth = 0
    for j in range(i, len(s)):
        c = s[j]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return j
    return -1


def top_level_split_shift(inner):
    """If inner is `X >> 0x20` with the shift at paren depth 0, return X."""
    depth = 0
    idx = -1
    for j, c in enumerate(inner):
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif depth == 0 and inner.startswith(' >> 0x20', j):
            idx = j
    if idx >= 0 and inner[idx:].strip() == '>> 0x20':
        return inner[:idx]
    return None


def rewrite(src):
    bitvars = {name for typ, name in DECL.findall(src)}
    out = []
    i = 0
    n = 0
    key = '(float)'
    while True:
        k = src.find(key, i)
        if k < 0:
            out.append(src[i:])
            break
        out.append(src[i:k])
        j = k + len(key)
        rest = src[j:]
        repl = None
        end = j
        if rest.startswith('('):
            close = match_paren(src, j)
            inner = src[j + 1:close]
            x = top_level_split_shift(inner)
            if x is not None:
                xs = x.strip()
                if xs.startswith('(ulong)') or xs.startswith('(uint64_t)') or xs in bitvars:
                    if xs.startswith('(ulong)'):
                        xs = xs[len('(ulong)'):]
                    elif xs.startswith('(uint64_t)'):
                        xs = xs[len('(uint64_t)'):]
                    repl = f'lift_f32hi((uint64_t)({xs}))'
                    end = close + 1
        elif rest.startswith('*(undefined8 *)') or rest.startswith('*(ulong *)') or rest.startswith('*(undefined4 *)'):
            p = j + rest.index(')') + 1
            if src[p] == '(':
                close = match_paren(src, p)
                repl = f'lift_f32lo({src[j:close + 1]})'
                end = close + 1
            else:
                m = re.match(r'\w+', src[p:])
                if m:
                    repl = f'lift_f32lo({src[j:p + m.end()]})'
                    end = p + m.end()
        else:
            m = re.match(r'\w+', rest)
            if m and m.group(0) in bitvars and not re.match(r'\w+\s*(\[|\.|->|\()', rest):
                repl = f'lift_f32lo((uint64_t)({m.group(0)}))'
                end = j + m.end()
        if repl is None:
            out.append(key)
            i = j
        else:
            out.append(repl)
            i = end
            n += 1
    return ''.join(out), n


def main():
    args = sys.argv[1:]
    dry = '--dry' in args
    args = [a for a in args if a != '--dry']
    files = args or sorted(glob.glob(os.path.join(ROOT, 'native_port', 'lift', 'generated', '*.c')))
    total = 0
    nfiles = 0
    for f in files:
        src = open(f).read()
        new, n = rewrite(src)
        if n:
            total += n
            nfiles += 1
            if not dry:
                open(f, 'w').write(new)
    print(f'fixfloatbits: {total} casts in {nfiles} files{" (dry run)" if dry else ""}')


if __name__ == '__main__':
    main()
