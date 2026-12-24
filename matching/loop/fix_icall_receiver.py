#!/usr/bin/env python3
"""Restores the receiver of virtual calls that the decompile dropped: lift_icall((void *)(*OBJ + off)) with no
further arguments becomes lift_icall((void *)(*OBJ + off), (void *)OBJ). A virtual call always passes the object in
x0; without it the callee runs on whatever x0 held. Adding the argument is harmless when the callee takes none.

Handles OBJ as a plain identifier or a dereference of the form *(T **)EXPR. Leaves GOT-slot calls (&PTR_x) and
anything else alone. Prints the files it changed.

usage: fix_icall_receiver.py [files...]   (default: every generated body)
"""
import os
import glob, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
files = sys.argv[1:] or sorted(glob.glob(ROOT + '/native_port/lift/generated/0x*.c'))

def calls(s):
    i = 0
    while True:
        j = s.find('lift_icall(', i)
        if j < 0:
            return
        k = j + len('lift_icall('); d = 1; top = False
        while d:
            c = s[k]
            if c == '(': d += 1
            elif c == ')': d -= 1
            elif c == ',' and d == 1: top = True
            k += 1
        yield j, k, s[j + len('lift_icall('):k - 1], top
        i = k

SIMPLE = re.compile(r'^\(void \*\)\(\*([A-Za-z_]\w*)(?: \+ (?:0x[0-9a-f]+|\d+))?\)$')
DEREF = re.compile(r'^\(void \*\)\(\*\*(\((?:\w+ )?\w+ \*\*\)\w+)(?: \+ (?:0x[0-9a-f]+|\d+))?\)$')
total = 0
for f in files:
    s = open(f).read()
    out, last, n = [], 0, 0
    for j, k, inner, top in calls(s):
        if top:
            continue
        m = SIMPLE.match(inner.strip())
        recv = m.group(1) if m else None
        if not recv:
            m = DEREF.match(inner.strip())
            recv = '*' + m.group(1) if m else None
        if not recv:
            continue
        out.append(s[last:k - 1]); out.append(', (void *)%s)' % recv); last = k; n += 1
    if n:
        out.append(s[last:])
        open(f, 'w').write(''.join(out))
        total += n
        print('%s: %d' % (f.split('/')[-1], n))
print('%d receivers restored' % total)
