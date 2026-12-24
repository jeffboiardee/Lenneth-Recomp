"""Appends a trap to native_port/lift/trap_stubs.cpp for each undefined symbol in the last valkyrie_game link.
C++ names in the linker output are demangled, so their mangled forms are recovered from `nm -u` of the objects."""
import os
import re, subprocess, glob
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
log = open(R + '/matching/loop/work/build.log').read()
undef = [m.group(1) for m in re.finditer(r'^  "(.+)", referenced from:', log, re.M)]
plain = [n for n in undef if n.startswith('_') and '(' not in n]
demangled = set(n for n in undef if n not in plain)
mangled = []
if demangled:
    objs = glob.glob(R + '/native_port/build/macos-arm64/CMakeFiles/valkyrie_game.dir/**/*.o', recursive=True)
    syms = set()
    for i in range(0, len(objs), 400):
        out = subprocess.run(['nm', '-u'] + objs[i:i + 400], capture_output=True, text=True).stdout
        syms.update(l.strip() for l in out.splitlines() if l.strip().startswith('__Z'))
    syms = sorted(syms)
    dem = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt', '-_'], input='\n'.join(syms),
                         capture_output=True, text=True).stdout.splitlines()
    for m, d in zip(syms, dem):
        if d in demangled:
            mangled.append(m)
            demangled.discard(d)
p = R + '/native_port/lift/trap_stubs.cpp'
s = open(p).read()
# Drop traps (only loop-added ones, id >= 100) whose symbol now has a real definition (duplicate symbol).
dups = set(re.findall(r"^duplicate symbol '([^']+)'", log, re.M))
if dups:
    entries = re.findall(r'extern "C" void lift_trap_(\d+)\(void\) __asm__\("([^"]+)"\);', s)
    names = [nm for _, nm in entries]
    dem = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt', '-_'], input='\n'.join(names), capture_output=True, text=True).stdout.splitlines()
    for (i, nm), d in zip(entries, dem):
        if int(i) >= 100 and (d in dups or nm in dups or nm.lstrip('_') in dups):
            s = re.sub(r'extern "C" void lift_trap_%s\(void\)[^\n]*\n' % i, '', s)
            print('untrapped', nm)
have = set(re.findall(r'__asm__\("([^"]+)"\)', s))
n = max(int(x) for x in re.findall(r'lift_trap_(\d+)', s)) + 1
add, new = '', []
for nm in plain + mangled:
    if nm in have or nm in new:
        continue
    add += f'extern "C" void lift_trap_{n}(void) __asm__("{nm}");\nextern "C" void lift_trap_{n}(void) {{ lift_trap_report("{nm}"); }}\n'
    new.append(nm)
    n += 1
open(p, 'w').write(s + add)
open(R + '/matching/trap_stub_names.txt', 'a').write(''.join(x + '\n' for x in new))
print('trapped', len(new), 'symbols' + ('; could not map: ' + '; '.join(sorted(demangled)) if demangled else ''))
