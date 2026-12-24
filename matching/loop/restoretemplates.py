"""Restores vaddr-dispatch templates (matching/loop/baseline_templates.txt, from before 2026-12-18) for names whose
template the lifter replaced with a typed declaration but whose symbol is undefined at link (no compiled body).
Removes loop-added traps (id >= 100) for those names. Input: names on argv, or the undefined C++ names in build.log."""
import os
import re, sys, subprocess
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
base = {}
for l in open(R + '/matching/loop/baseline_templates.txt'):
    m = re.match(r'template <class\.\.\. A> inline long (\w+)\(', l)
    if m: base[m.group(1)] = l
names = set(sys.argv[1:])
if not names:
    log = open(R + '/matching/loop/work/build.log').read()
    for m in re.finditer(r'^  "([^"]+)", referenced from:', log, re.M):
        names.add(m.group(1).lstrip('_').split('(')[0])
sp = R + '/native_port/lift/engine_stubs.h'; s = open(sp).read()
restored = []
for n in sorted(names):
    if n not in base or re.search(r'^template <class\.\.\. A> inline long %s\(' % n, s, re.M): continue
    lines = [l for l in s.split('\n') if re.match(r'^(extern "C" )?[\w \*]+?\b%s\(' % n, l)]
    if not lines: continue
    s = s.replace(lines[0] + '\n', base[n], 1)
    for l in lines[1:]: s = s.replace(l + '\n', '', 1)
    restored.append(n)
open(sp, 'w').write(s)
tp = R + '/native_port/lift/trap_stubs.cpp'; t = open(tp).read()
entries = re.findall(r'extern "C" void lift_trap_(\d+)\(void\) __asm__\("([^"]+)"\);', t)
dem = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt', '-_'], input='\n'.join(e[1] for e in entries), capture_output=True, text=True).stdout.splitlines()
for (i, nm), d in zip(entries, dem):
    if int(i) >= 100 and d.split('(')[0] in restored:
        t = re.sub(r'extern "C" void lift_trap_%s\(void\)[^\n]*\n' % i, '', t)
open(tp, 'w').write(t)
print('restored templates:', restored)
