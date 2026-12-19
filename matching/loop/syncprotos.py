#!/usr/bin/env python3
"""usage: syncprotos.py <addr-list-file>

After re-lifting bodies whose prototypes changed (e.g. a hidden `this` became explicit), rewrites the typed
prototypes in engine_stubs.h for every function those bodies define, so callers see the new signature. The
incremental lifter only replaces variadic declarations, never typed ones. Templates (vaddr bridges) and
hand-ported names are left alone. Prints each replaced line.
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "matching"))
import lift_boot as lb  # noqa: E402

gen = ROOT / "native_port" / "lift" / "generated"
header = ROOT / "native_port" / "lift" / "engine_stubs.h"
addrs = [a.strip() for a in pathlib.Path(sys.argv[1]).read_text().split() if a.strip()]
names = set()
for a in addrs:
    p = gen / f"{a}.c"
    if p.exists():
        names.update(m.group(2) for m in lb.C_FUNCTION_DEF.finditer(p.read_text()))
names -= lb.HAND_PORTED_ENGINE
text = header.read_text()
known = set(re.findall(r"\bstruct (\w+)", text)) | set(re.findall(r"\b(?:struct|class) (\w+)",
                                                                    (ROOT / "native_port/lift/ghidra_shim.h").read_text()))
protos = lb.engine_typed_prototypes(gen, names, known)
changed = 0
lines = text.split("\n")
for i, line in enumerate(lines):
    if line.startswith("template") or line.startswith("#") or "inline" in line:
        continue
    m = re.match(r'^(?:extern "C" )?[\w \*]+?\b(\w+)\([^;{}]*\);$', line)
    if not m or m.group(1) not in protos:
        continue
    proto, c_linked = protos[m.group(1)]
    new = f'extern "C" {proto};' if c_linked else f"{proto};"
    if new != line:
        print(f"- {line}\n+ {new}")
        lines[i] = new
        changed += 1
header.write_text("\n".join(lines))
print(f"syncprotos: {changed} prototypes rewritten ({len(names)} names defined, {len(protos)} typed)")
