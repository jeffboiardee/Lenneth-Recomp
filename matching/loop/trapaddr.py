"""usage: trapaddr.py <trap symbol>  -> prints the vaddr of the game function behind a LIFT-TRAP name.
Trap names are lifted C names (Class_Method / Ns_Class_Method, Itanium-mangled with lift params), so the
ELF symbol is found by matching the nested-name prefix and the lifted parameter count against dynsyms."""
import os
import re, sys, subprocess
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
name = sys.argv[1].lstrip('_')
m0 = re.fullmatch(r'FUN_([0-9a-f]{8})', name)
if m0:  # unnamed function: ghidra address in the name
    print('0x%x' % (int(m0.group(1), 16) - 0x100000), name); sys.exit(0)
if name.startswith('Z'):
    m = re.match(r'Z(\d+)', name); n = int(m.group(1)); base = name[m.end():m.end() + n]
else:
    base = name
parts = base.split('_')
syms = {}
for l in open(R + '/analysis/dynsyms_defined.txt'):
    f = l.split()
    if len(f) == 3 and f[1] in 'Tt': syms.setdefault(f[2], int(f[0], 16))
cands = []
for s, a in syms.items():
    if not s.startswith('_ZN'): 
        if s == base: cands.append((s, a))
        continue
    comps, i, dtor = [], 3, False
    while i < len(s) and (s[i].isdigit() or s[i] in 'CD'):
        if s[i] in 'CD':
            dtor = dtor or s[i] == 'D'; comps.append(comps[-1]); i += 2; continue
        m = re.match(r'\d+', s[i:]); k = int(m.group(0)); i += len(m.group(0)); comps.append(s[i:i + k]); i += k
    if i < len(s) and s[i] == 'E' and '_'.join(comps) == base and not dtor:
        cands.append((s, a))
cands.sort(key=lambda x: x[0])
if cands: print('0x%x' % cands[0][1], cands[0][0])
