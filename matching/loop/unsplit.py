#!/usr/bin/env python3
"""usage: unsplit.py <0xaddr>...   (generated body addresses)

Ghidra splits one stack object (a Mat4, a z_stream, a Vec3 pair) into separate locals named by stack offset:
local_100, uStack_f8, uStack_f0 ... When the body passes &local_100 to a callee that writes the whole object, the host
compiler's separate locals overflow (stack-protector abort, or silent corruption). This regroups each run of
adjacent locals (offset + size == previous offset, a member of the run address-taken or an array) into one struct
with reference aliases, so the names keep working and the addresses are contiguous as in the original frame.

Each run becomes one 16-aligned byte buffer, and every local a typed reference at its original offset in it (Ghidra
places 8-byte values at 4-aligned offsets, so a struct would not reproduce the layout). Prints what it grouped.
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
GEN = ROOT / "native_port" / "lift" / "generated"
SIZES = {
    "undefined8": 8, "long": 8, "ulong": 8, "double": 8, "longlong": 8, "ulonglong": 8, "undefined8_t": 8,
    "float": 4, "int": 4, "uint": 4, "undefined4": 4,
    "undefined2": 2, "short": 2, "ushort": 2,
    "undefined1": 1, "char": 1, "byte": 1, "bool": 1, "uchar": 1, "undefined": 1,
}
DECL = re.compile(r"^  (?:alignas\(\d+\) )?([A-Za-z_][\w ]*?)\s*(\*?)\s*\b((?:local|[a-zA-Z]*Stack)_([0-9a-f]+))(?:\s*\[(0x[0-9a-f]+|\d+)\])?;$")


def size_of(ctype, ptr, count):
    if ptr:
        base = 8
    else:
        base = SIZES.get(ctype.replace("unsigned char", "uchar").strip())
        if base is None:
            return None, None
    if count:
        n = int(count, 0)
        return base * n, base
    return base, base


def process(path):
    text = path.read_text()
    m = re.search(r"\n\{\n", text)
    if not m:
        return []
    start = m.end()
    lines = text[start:].split("\n")
    decls = []
    end = len(lines)
    for i, line in enumerate(lines):
        if line.strip() == "":
            end = i
            break
        d = DECL.match(line)
        if not d:
            continue
        ctype, ptr, name, off, count = d.groups()
        size, align = size_of(ctype, ptr, count)
        if size is None:
            continue
        decls.append((i, int(off, 16), size, align, name, line.strip()))
    if not decls:
        return []
    body = "\n".join(lines[end:])
    # Runs: sort by descending offset (higher offset = lower address); adjacent when off - size == next off, or when
    # the gap is alignment padding (under 8 bytes, next local aligned to its size), as after a trailing bool field
    # inside a struct (ss::State: local_1c2 ends at 0x1c1, local_1c0 follows).
    decls.sort(key=lambda d: -d[1])
    runs, cur = [], [decls[0]]
    for d in decls[1:]:
        prev = cur[-1]
        gap = (prev[1] - prev[2]) - d[1]
        if gap == 0 or (0 < gap < 8 and d[1] % min(max(d[2], 1), 8) == 0):
            cur.append(d)
        else:
            runs.append(cur)
            cur = [d]
    runs.append(cur)
    grouped = []
    names = []
    new_lines = list(lines)
    for run in runs:
        if len(run) < 2:
            continue
        taken = any(re.search(rf"&\s*{d[4]}\b", body) or "[" in d[5] for d in run)
        if not taken:
            continue
        base = run[0][1]
        total = base - (run[-1][1] - run[-1][2])
        tag = f"lift_frame_{base:x}"
        decls_out = [f"  alignas(16) unsigned char {tag}[{total:#x}];"]
        for d in run:
            decl = re.sub(r"^alignas\(\d+\) ", "", d[5])
            arr = re.search(r"\[(0x[0-9a-f]+|\d+)\]", decl)
            ctype = decl[: decl.index(d[4])].strip()
            at = base - d[1]
            if arr:
                decls_out.append(f"  {ctype} (&{d[4]})[{arr.group(1)}] = *({ctype} (*)[{arr.group(1)}])({tag} + {at:#x});")
            else:
                decls_out.append(f"  {ctype} &{d[4]} = *({ctype} *)({tag} + {at:#x});")
        first = min(d[0] for d in run)
        for d in run:
            new_lines[d[0]] = None
        new_lines[first] = "\n".join(decls_out)
        names.extend(d[4] for d in run)
        grouped.append(f"{tag}[{len(run)}]")
    if grouped:
        out = text[:start] + "\n".join(l for l in new_lines if l is not None)
        # A reference alias makes decltype(name) a T&; the lifter's (decltype(name))value casts need the value type.
        for n in names:
            out = out.replace(f"(decltype({n}))", f"(std::remove_reference_t<decltype({n})>)")
        if "#include <type_traits>" not in out:
            out = "#include <type_traits>\n" + out
        path.write_text(out)
    return grouped


for a in sys.argv[1:]:
    g = process(GEN / f"{a}.c")
    print(a, " ".join(g) if g else "-")
