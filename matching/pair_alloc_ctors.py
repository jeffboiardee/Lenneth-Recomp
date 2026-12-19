#!/usr/bin/env python3
"""Pairs each operator_new(N) in the boot decompile with the constructor it feeds.

For every `VAR = operator_new(N);` in analysis/boot_decomp/*.c, looks ahead for the
first call whose first argument is VAR and whose callee is a constructor
(`Class::Class(...)` or `Class::Class<...>(...)`). Writes one row per allocation to
analysis/alloc_ctor_pairs.tsv and one summary row per class to
analysis/engine_object_sizes.tsv, using the most frequent allocation size.

Run from the repo root: python3 matching/pair_alloc_ctors.py [decomp_dir]
Outputs are written beside decomp_dir as <name>_alloc_ctor_pairs.tsv and
<name>_engine_object_sizes.tsv.
"""

import collections
import re
import sys
from pathlib import Path

DECOMP_DIR = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("analysis/boot_decomp")
PAIRS_OUT = DECOMP_DIR.parent / f"{DECOMP_DIR.name}_alloc_ctor_pairs.tsv"
SIZES_OUT = DECOMP_DIR.parent / f"{DECOMP_DIR.name}_engine_object_sizes.tsv"

ALLOC_RE = re.compile(r"(\w+)\s*=\s*operator_new\((0x[0-9a-fA-F]+|\d+)\s*[,)]")
CALL_RE = re.compile(r"([A-Za-z_][\w:]*)\(\s*(\w+)\s*[,)]")
FUNC_COMMENT_RE = re.compile(r"/\*\s*(.+?)\s*\*/", re.S)
LOOKAHEAD_LINES = 25


def class_of_ctor(callee):
    """Return the class name if callee is a constructor, else None.

    Qualified form is Class::Class. Ghidra also prints unqualified constructors
    as a bare capitalized name (FileUtils(this)); FUN_ names are not constructors.
    """
    parts = callee.split("::")
    if len(parts) == 1:
        return callee if callee[:1].isupper() else None
    owner, last = parts[-2], parts[-1]
    if owner == last or last.startswith(owner + "<"):
        return "::".join(parts[:-1])
    return None


def enclosing_name(text):
    head = text.split("\n\n", 1)[0]
    m = FUNC_COMMENT_RE.search(text)
    return m.group(1).split("\n")[0] if m else head.splitlines()[0]


def scan_file(path):
    text = path.read_text(errors="replace")
    lines = text.splitlines()
    func = enclosing_name(text)
    rows = []
    for i, line in enumerate(lines):
        m = ALLOC_RE.search(line)
        if not m:
            continue
        var, size_text = m.group(1), m.group(2)
        size = int(size_text, 16) if size_text.startswith("0x") else int(size_text)
        hit = None
        for j in range(i + 1, min(i + 1 + LOOKAHEAD_LINES, len(lines))):
            for call in CALL_RE.finditer(lines[j]):
                cls = class_of_ctor(call.group(1))
                if cls and call.group(2) == var:
                    hit = cls
                    break
            if hit:
                break
        rows.append((path.name, func, size, var, hit or "(no ctor)"))
    return rows


def main():
    all_rows = []
    for path in sorted(DECOMP_DIR.glob("*.c")):
        all_rows.extend(scan_file(path))

    with PAIRS_OUT.open("w") as f:
        f.write("file\tfunction\tsize\tvar\tclass\n")
        for row in all_rows:
            f.write("\t".join(str(c) for c in row) + "\n")

    sizes = collections.defaultdict(collections.Counter)
    for _, _, size, _, cls in all_rows:
        sizes[cls][size] += 1

    with SIZES_OUT.open("w") as f:
        f.write("class\tsize\tsize_votes\tall_sizes\n")
        for cls in sorted(sizes):
            best, _ = sizes[cls].most_common(1)[0]
            seen = ",".join(f"0x{s:x}:{n}" for s, n in sorted(sizes[cls].items()))
            f.write(f"{cls}\t0x{best:x}\t{sizes[cls][best]}\t{seen}\n")

    print(f"allocations paired={len(all_rows)} classes={len(sizes)}")


if __name__ == "__main__":
    main()
