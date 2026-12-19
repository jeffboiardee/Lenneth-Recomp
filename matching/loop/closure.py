#!/usr/bin/env python3
"""closure.py <decomp_dir> <out_targets.tsv>: lists callees of the decompiled bodies that are not lifted/hand-registered."""
import re, subprocess, sys, pathlib, glob, collections
R = pathlib.Path('/Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5')
D = pathlib.Path(sys.argv[1]); out = sys.argv[2]
syms = []
for l in (R/'analysis/dynsyms_defined.txt').read_text().splitlines():
    p = l.split()
    if len(p) == 3 and p[1] in 'TtWw': syms.append((int(p[0],16), p[2]))
dem = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt'], input='\n'.join(m for _,m in syms), capture_output=True, text=True).stdout.splitlines()
byname = collections.defaultdict(list)
for (a,m),d in zip(syms,dem):
    base = d.split('(')[0] if '(' in d else d
    if base.startswith('non-virtual thunk') or base.startswith('virtual thunk'): continue
    byname[base.replace('::','_').strip()].append((a,d))
    byname[base.strip()].append((a,d))
bysuffix = collections.defaultdict(set)
for k,v in list(byname.items()):
    if '::' in k: bysuffix[k.rsplit('::',1)[1]].update(a for a,_ in v)
gen = {int(p.stem[2:],16) for p in (R/'native_port/lift/generated').glob('0x*.c')}
hand = set()
for f in glob.glob(str(R/'native_port/lift/*.cpp')):
    for m in re.finditer(r'0x([0-9a-fA-F]{5,7})UL', open(f, errors='ignore').read()): hand.add(int(m.group(1),16))
rows = {}; amb = []
funnames = {}
for c in D.glob('0x*.c'):
    txt = c.read_text()
    txt = txt.split('*/',1)[-1] if False else txt
    for m in set(re.findall(r'\bFUN_([0-9a-fA-F]{8})\b', txt)):
        ga = int(m,16)
        if ga >= 0x100000 and (ga-0x100000) not in gen and (ga-0x100000) not in hand and ga not in gen: rows[ga-0x100000] = 'FUN_'+m
    for name in set(re.findall(r'\b([A-Za-z_][A-Za-z_0-9]*(?:::[~A-Za-z_0-9]+)+|[A-Za-z_][A-Za-z_0-9]*)\s*\(', txt)):
        if name.startswith('cri') or name in ('if','while','for','switch','return','sizeof','operator_new') : continue
        cands = byname.get(name)
        if cands: addrs = sorted({a for a,_ in cands})
        elif '::' not in name and len(bysuffix.get(name,()))==1: addrs = sorted(bysuffix[name]); amb.append(('bare-match '+name,[hex(addrs[0])]))
        else: continue
        if len(addrs) > 1: amb.append(('overloads '+name, [hex(a) for a in addrs]))
        for a in addrs:
            if a+0x100000 in gen or a in hand: continue
            rows[a] = name.replace('::','__') + ('' if len(addrs)==1 else '_%x'%a)
with open(out,'w') as f:
    f.write('name\tentry\n')
    for a,n in sorted(rows.items()): f.write(f'{n}\t0x{a+0x100000:x}\n')
print(len(rows),'unlifted callees ->',out)
for n,a in amb: print('NOTE',n,a)
