"""classtargets.py <out.tsv> <Class> [<Class> ...]: unlifted defined functions whose mangled name is a member of one
of the classes/namespaces (prefix _ZN<len><Class>), as a GhidraDecompileBoot target list (Ghidra = vaddr+0x100000)."""
import sys, os, re, subprocess
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
out, classes = sys.argv[1], sys.argv[2:]
enc = [''.join('%d%s' % (len(x), x) for x in c.split('::')) for c in classes]
prefixes = tuple('_ZN' + e for e in enc) + tuple('_ZNK' + e for e in enc)
gen = {p[:-2] for p in os.listdir(R + '/native_port/lift/generated')}
hand = set()
for f in os.listdir(R + '/native_port/lift'):
    if f.endswith('.cpp'):
        hand.update(int(x, 16) for x in re.findall(r'0x([0-9a-fA-F]{5,7})UL', open(R + '/native_port/lift/' + f, errors='ignore').read()))
rows, seen = [], set()
for l in open(R + '/analysis/dynsyms_defined.txt'):
    p = l.split()
    if len(p) != 3 or p[1] not in 'TtWw' or not p[2].startswith(prefixes):
        continue
    a = int(p[0], 16)
    if a in seen or a in hand or '0x%x' % (a + 0x100000) in gen:
        continue
    seen.add(a)
    rows.append(('m_%x' % a, '0x%x' % (a + 0x100000)))
open(out, 'w').write('name\tentry\n' + ''.join('%s\t%s\n' % r for r in rows))
print(len(rows), 'targets')
