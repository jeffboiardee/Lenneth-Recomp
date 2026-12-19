#!/usr/bin/env python3
"""Adds a lift_fn_register line to generated bodies that have none (the generator skips them when a header
declares the same name with other parameter types: every C++ overload). Without one, a vtable slot or lift_fcall
to that vaddr aborts with "no host function registered".

The registration names the exact function type in a static_cast, which selects the right overload. The vaddr comes
from the file name (ghidra address - 0x100000). Skips a vaddr that a hand port or another generated body already
registers, variadic definitions, and definitions it cannot parse. Prints what it changed and what it skipped.

usage: addregs2.py [--dry-run]
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
LIFT = ROOT / "native_port" / "lift"
GEN = LIFT / "generated"
REG = re.compile(r"lift_fn_register\s+\w+\s*\(\s*0x([0-9a-fA-F]+)UL")

registered = set()
for p in list(LIFT.glob("*.cpp")) + list(GEN.glob("0x*.c")):
    registered.update(int(v, 16) for v in REG.findall(p.read_text(errors="replace")))

def definition(lines):
    """(return type, name, params text) of the first function definition: the header lines before the first '{'."""
    try:
        brace = next(i for i, l in enumerate(lines) if l.strip() == "{")
    except StopIteration:
        return None
    end = brace
    while end > 0 and not lines[end - 1].strip():
        end -= 1
    start = end
    while start > 0 and lines[start - 1].strip() and not lines[start - 1].startswith(("#include", "//", "/*")):
        start -= 1
    head = " ".join(l.strip() for l in lines[start:end])
    if ";" in head:
        head = head[head.rindex(";") + 1:].strip()
    m = re.match(r"(.*?)\b([A-Za-z_]\w*)\s*\((.*)\)\s*(?:LIFT_C_LABEL\(.*\))?\s*$", head)
    if not m:
        return None
    return m.group(1), m.group(2), m.group(3)

def param_type(p):
    p = p.strip()
    if "(" in p or "[" in p:
        return None
    m = re.match(r"(.*?[\s*&])\s*([A-Za-z_]\w*)$", p)
    return (m.group(1) if m else p).strip()

changed, skipped = [], []
for path in sorted(GEN.glob("0x*.c")):
    text = path.read_text(errors="replace")
    if "lift_fn_register" in text:
        continue
    vaddr = int(path.stem, 16) - 0x100000
    if vaddr < 0x2d8820:  # .plt import stubs: not game functions
        skipped.append((path.name, "plt stub"))
        continue
    if vaddr in registered:
        skipped.append((path.name, "vaddr registered elsewhere"))
        continue
    d = definition(text.split("\n"))
    if not d:
        skipped.append((path.name, "no definition found"))
        continue
    ret, name, params = d
    if "..." in params:
        skipped.append((path.name, "variadic"))
        continue
    extern_c = 'extern "C"' in ret
    ret = ret.replace('extern "C"', "").replace("__thiscall", "").replace("__cdecl", "").strip()
    plist = [] if params.strip() in ("", "void") else params.split(",")
    types = [param_type(p) for p in plist]
    if any(t is None for t in types) or not ret:
        skipped.append((path.name, "unparsed signature"))
        continue
    line = "static lift_fn_register lift_reg_%s_%x(0x%xUL, (void *)static_cast<%s (*)(%s)>(&%s));" % (
        name, vaddr, vaddr, ret, ", ".join(types), name)
    changed.append((path.name, line))
    if "--dry-run" not in sys.argv:
        path.write_text(text.rstrip("\n") + "\n\n" + line + "\n")
    registered.add(vaddr)

for n, l in changed:
    print("registered", n, l[:160])
for n, why in skipped:
    print("skipped", n, why)
print("%d registered, %d skipped" % (len(changed), len(skipped)))
