#!/usr/bin/env python3
"""Declares C++ overload bodies that the lifter renamed NAME__0x<addr>, so callers of NAME with those argument types
resolve to them.

dedupe_definition_names renames a second body of NAME (a C++ overload with other parameter types) to NAME__0x<addr>
and engine_stubs.h keeps only the first prototype, so a caller passing the other overload's types fails with "no
matching function". For each such body (not excluded by CMake) whose parameter types differ from every typed NAME
declaration, this appends after the first NAME declaration:
    RET NAME__0x<addr>(PARAMS);
    inline RET NAME(PARAMS) { return NAME__0x<addr>(args); }
Names declared by a variadic template (vaddr bridge) are skipped: the template already accepts any arguments.
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "matching"))
import lift_boot as lb  # noqa: E402

GEN = ROOT / "native_port" / "lift" / "generated"
HDR = ROOT / "native_port" / "lift" / "engine_stubs.h"
excluded = lb.cmake_excluded_addresses()
text = HDR.read_text()
DEF = re.compile(r'^(extern "C" )?([A-Za-z_][\w *]*?)\s*\b((\w+?)__0x([0-9a-f]+))\(([^();{}]*)\)\s*\{', re.M)


TYPEDEFS = {"ulong": "unsigned long", "uint": "unsigned int", "ushort": "unsigned short", "uchar": "unsigned char",
            "undefined8": "unsigned long long", "undefined4": "unsigned int", "size_t": "unsigned long"}


def ptypes(params):
    params = " ".join(params.split())
    if params in ("", "void"):
        return []
    out = []
    for p in params.split(","):
        ty = re.sub(r"\s*\b\w+$", "", p.strip())
        for short, long_ in TYPEDEFS.items():
            ty = re.sub(rf"\b{short}\b", long_, ty)
        out.append(" ".join(ty.replace("*", " * ").split()))
    return out


# A vaddr a hand port registers is served by the hand port, never by a generated overload copy.
hand = set()
for hp in (ROOT / "native_port" / "lift").glob("*.cpp"):
    hand.update(int(v, 16) for v in re.findall(r"lift_fn_register\s+\w+\s*\(\s*0x([0-9a-fA-F]+)UL", hp.read_text()))
added = []
for path in sorted(GEN.glob("0x*.c")):
    if int(path.stem, 16) in excluded:
        continue
    m = DEF.search(path.read_text())
    if not m or m.group(1):
        continue
    ret = " ".join(t for t in m.group(2).split() if t not in lb.CALL_QUALIFIERS)
    full, base, params = m.group(3), m.group(4), " ".join(m.group(6).split())
    if "..." in params or f" {full}(" in text or base.startswith("lift_") or int(path.stem, 16) - 0x100000 in hand:
        continue
    if re.search(rf"^template <class\.\.\. A> inline long {re.escape(base)}\(", text, re.M):
        continue
    decls = re.findall(rf"^(?:extern \"C\" )?[^\n;(){{}}#]*?\b{re.escape(base)}\(([^;{{}}()]*)\)\s*(?:;|\{{)", text, re.M)
    if not decls:
        continue
    mine = ptypes(params)
    if any(ptypes(d) == mine for d in decls):
        continue
    names = [p.strip().split()[-1].lstrip("*") for p in params.split(",")] if mine else []
    call = f"{full}({', '.join(names)})"
    body = f"{call};" if ret == "void" else f"return {call};"
    lines = [f"{ret} {full}({params});", f"inline {ret} {base}({params}) {{ {body} }}"]
    # Appended at the end of the header, where every struct the parameters name is declared.
    text = text.rstrip("\n") + "\n" + "\n".join(lines) + "\n"
    added.append(full)

# Same-name overloads (different arity, so dedupe_definition_names kept both names): declare every live body of a
# name defined two or more times whose parameter types no header declaration has.
PLAIN = re.compile(r'^(extern "C" )?([A-Za-z_][\w *]*?)\s*\b(\w+)\(([^();{}]*)\)\s*\{', re.M)
groups = {}
for path in sorted(GEN.glob("0x*.c")):
    if int(path.stem, 16) in excluded or int(path.stem, 16) - 0x100000 in hand:
        continue
    m = PLAIN.search(path.read_text())
    if not m or m.group(1) or "__0x" in m.group(3) or m.group(3).startswith(("FUN_", "lift_", "thunk_")):
        continue
    groups.setdefault(m.group(3), []).append(m)
for name, defs in sorted(groups.items()):
    if len(defs) < 2 or re.search(rf"^template <class\.\.\. A> inline long {re.escape(name)}\(", text, re.M):
        continue
    decls = re.findall(rf"^(?:extern \"C\" )?[^\n;(){{}}#]*?\b{re.escape(name)}\(([^;{{}}()]*)\)\s*(?:;|\{{)", text, re.M)
    if re.search(rf'^extern "C"[^\n]*\b{re.escape(name)}\(', text, re.M):
        continue
    for m in defs:
        params = " ".join(m.group(4).split())
        if "..." in params or any(ptypes(d) == ptypes(params) for d in decls):
            continue
        ret = " ".join(x for x in m.group(2).split() if x not in lb.CALL_QUALIFIERS)
        text = text.rstrip("\n") + f"\n{ret} {name}({params});\n"
        decls.append(params)
        added.append(f"{name}({params[:30]})")
HDR.write_text(text)
print(f"addoverloads: {len(added)} overloads declared {added[:12]}")
