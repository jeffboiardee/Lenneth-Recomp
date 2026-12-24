"""For each pending (excluded) generated body, find 'use of undeclared identifier X' errors where X is defined by
another generated body, and append a declaration copied from that definition to engine_stubs.h."""
import re, subprocess, glob, os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NP = R + '/native_port'
pending = [l.strip() for l in open(NP + '/lift/excluded_pending.txt') if l.startswith('0x')]
defs = {}
for f in glob.glob(NP + '/lift/generated/0x*.c'):
    txt = open(f).read()
    for m in re.finditer(r'^((?:extern "C" )?[A-Za-z_][\w \*]*?)\s*(?:__thiscall\s*\n?\s*)?\b([A-Za-z_]\w*)\(([^;{]*?)\)\s*\n\{', txt, re.M):
        defs.setdefault(m.group(2), (m.group(1).strip(), m.group(3).replace('\n', ' ')))
stubs = open(NP + '/lift/engine_stubs.h').read()
other = open(NP + '/lift/ghidra_shim.h').read() + open(NP + '/lift/image_lib_stubs.h').read()
preludes = set()
for f in glob.glob(NP + '/lift/generated/0x*.c'):  # names some body declares locally (often variadic extern "C")
    preludes.update(re.findall(r'^extern "C" [^\n(]*?\b(\w+)\(\.\.\.\);', open(f).read(), re.M))
def declared_elsewhere(name):
    return name in preludes or re.search(r'\b' + name + r'\s*\(', other) is not None
added = []
for p in pending:
    out = subprocess.run([R + '/matching/loop/errs.sh', p], capture_output=True, text=True).stdout
    for name in set(re.findall(r"use of undeclared identifier '(\w+)'", out)):
        if not name.startswith('__') and name in defs and name not in added and not re.search(r'\b' + name + r'\s*\(', stubs) and not declared_elsewhere(name):
            ret, params = defs[name]
            added.append(name)
            stubs += f'{ret} {name}({params});\n'
open(NP + '/lift/engine_stubs.h', 'w').write(stubs)
print('declared', len(added), added)
