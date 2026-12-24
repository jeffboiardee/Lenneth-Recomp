"""Pairs `extern "C" long NAME(...);` in engine_stubs.h with a generated C++ definition of NAME. The variadic C
declaration makes callers bind to the unmangled C symbol (a trap) and, on Darwin arm64, pass arguments with the
variadic convention. Replaces the declaration with the definition's typed prototype and gives the definition C linkage."""
import os
import re, glob
NP = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))) + '/native_port'
sp = NP + '/lift/engine_stubs.h'
stubs = open(sp).read()
variadic = set(re.findall(r'^extern "C" long (\w+)\(\.\.\.\);$', stubs, re.M))
fixed = []
# Bodies from before 2026-12-18 work through vaddr dispatch; leave them alone (list from the first backup).
OLD = set(open(NP + '/../matching/loop/work/old_bodies.txt').read().split())
for f in glob.glob(NP + '/lift/generated/0x*.c'):
    if f.split('/')[-1] in OLD:
        continue
    txt = open(f).read()
    m = re.search(r'^(?!extern)([A-Za-z_][\w \*]*?)\s+(?:__thiscall\s*\n?\s*)?\b(\w+)\(([^;{]*?)\)\s*\n\{', txt, re.M)
    if not m or m.group(2) not in variadic:
        continue
    ret, name, params = m.group(1).strip(), m.group(2), m.group(3).replace('\n', ' ')
    if '__thiscall' in txt[m.start():m.end()]:
        continue  # member functions keep C++ linkage; their callers use typed C++ declarations
    txt = txt[:m.start()] + 'extern "C" ' + txt[m.start():]
    open(f, 'w').write(txt)
    stubs = re.sub(r'^extern "C" long %s\(\.\.\.\);$' % name, f'extern "C" {ret} {name}({params});', stubs, flags=re.M)
    fixed.append(name)
open(sp, 'w').write(stubs)
print('fixed', len(fixed), fixed)
