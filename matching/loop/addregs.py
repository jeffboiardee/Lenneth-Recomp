#!/usr/bin/env python3
"""Adds the missing lift_fn_register line to generated bodies whose definition was renamed NAME__0x<addr>.

lift_boot.py skips the registration when a header declares the same name with other parameter types (every C++
overload), and dedupe_definition_names then renames the body to a unique NAME__0x<addr>. Without a registration a
vtable slot or lift_fcall to that vaddr aborts with "no host function registered". The unique name makes a plain
reinterpret_cast registration safe. Skips variadic definitions. Prints the files it changed.
"""
import pathlib, re

ROOT = pathlib.Path(__file__).resolve().parents[2]
GEN = ROOT / "native_port" / "lift" / "generated"
DEF = re.compile(r'^(?:extern "C" )?[A-Za-z_][\w *]*?\s*\b(\w+__0x([0-9a-f]+))\(([^();{}]*)\)\s*\{', re.M)
# Vaddrs a hand port registers win: never register a generated copy over them.
hand = set()
for hp in (ROOT / "native_port" / "lift").glob("*.cpp"):
    hand.update(int(v, 16) for v in re.findall(r"lift_fn_register\s+\w+\s*\(\s*0x([0-9a-fA-F]+)UL", hp.read_text()))
changed = []
for path in sorted(GEN.glob("0x*.c")):
    text = path.read_text()
    if "lift_fn_register" in text:
        continue
    m = DEF.search(text)
    if not m or "..." in m.group(3) or m.group(2) != path.stem[2:]:
        continue
    vaddr = int(path.stem, 16) - 0x100000
    if vaddr in hand:
        continue
    text = text.rstrip("\n") + (f"\n\n\nstatic lift_fn_register lift_reg_{m.group(1)}({vaddr:#x}UL, "
                                f"reinterpret_cast<void *>(&{m.group(1)}));\n")
    path.write_text(text)
    changed.append(path.stem)
print(f"addregs: {len(changed)} registrations added {changed[:20]}")
