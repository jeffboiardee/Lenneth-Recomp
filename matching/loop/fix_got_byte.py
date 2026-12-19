#!/usr/bin/env python3
"""Fix generated bodies that read a GOT slot's own low byte where the original dereferences the slot.

The lifter maps each PTR_<sym>_<addr> to a byte lvalue at the GOT slot. Ghidra prints a byte load through the slot
(adrp/ldr x, [GOT]; ldrb w, [x]) as `(byte)PTR_x` or `(PTR_x & 1)`, which then tests the low byte of the pointer
value instead of the byte it points to (a guard variable, a libc++ string's short/long flag, a flag global).
Rewrites both forms to `*(unsigned char *)lift_load(&PTR_x, 0, 8)`.

usage: fix_got_byte.py <file.c>...   (prints the files it changed)
"""
import re, sys

PAT_AND = re.compile(r'\((PTR_[A-Za-z0-9_]+_00[0-9a-f]+) & 1\)')
PAT_CAST = re.compile(r'\((byte|char|uchar)\)(PTR_[A-Za-z0-9_]+_00[0-9a-f]+)\b(?!\s*[\[(])')

for path in sys.argv[1:]:
    s = open(path).read()
    t = PAT_AND.sub(lambda m: '(*(unsigned char *)lift_load(&%s, 0, 8) & 1)' % m.group(1), s)
    t = PAT_CAST.sub(lambda m: '(%s)*(unsigned char *)lift_load(&%s, 0, 8)' % (m.group(1), m.group(2)), t)
    if t != s:
        open(path, 'w').write(t)
        print(path)
