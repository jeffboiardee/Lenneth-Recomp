#!/usr/bin/env python3
"""Maps the undefined symbols of a valkyrie_game link failure to decompile targets.

Usage: python3 matching/resolve_undefined.py /tmp/build.log [out.tsv]

Reads the "Undefined symbols" block, demangles each name, and looks the flattened lift name (Class_method,
fine_lib_Class_method, FUN_00xxxxxx) up in analysis/elf_symbols.txt. Prints one line per symbol with its
classification and, when found, writes a Ghidra target TSV (name, entry) for the missing bodies so they can be
decompiled and lifted with `lift_boot.py --incremental`.
"""
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "analysis" / "elf_symbols.txt"
LIFT_DIR = ROOT / "native_port" / "lift"
GHIDRA_TO_VADDR = 0x100000
CXXFILT = "/opt/homebrew/opt/llvm/bin/llvm-cxxfilt"


def flatten(demangled: str) -> str:
    """C++ qualified name -> lift name: fine_lib::Lib_X::f(args) -> fine_lib_Lib_X_f; ~X -> dtor."""
    name = demangled.split("(", 1)[0].strip()
    parts = name.split("::")
    if parts[-1].startswith("~"):
        parts[-1] = "dtor"
    return "_".join(parts)


def load_symbols() -> dict:
    """lift name -> list of (raw vaddr, size, mangled)."""
    rows = []
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]{16})\s+(\d+)\s+FUNC\s+\S+\s+\S+\s+\S+\s+(\S+)", line)
        if m and int(m.group(1), 16):
            rows.append((int(m.group(1), 16), int(m.group(2)), m.group(3)))
    demangled = subprocess.run([CXXFILT] + [r[2] for r in rows], capture_output=True, text=True).stdout.splitlines()
    table: dict = {}
    for (vaddr, size, mangled), dem in zip(rows, demangled):
        table.setdefault(flatten(dem), []).append((vaddr, size, mangled))
        table.setdefault(mangled, []).append((vaddr, size, mangled))
    return table


def hand_definitions() -> dict:
    """Function name -> file for names defined in hand ports (any linkage)."""
    found: dict = {}
    for path in LIFT_DIR.glob("*.cpp"):
        for m in re.finditer(r"^(?:extern \"C\" )?[\w \*:<>]+?\b(\w+)\(([^;{}()]*)\)\s*(?:const\s*)?\{", path.read_text(), re.M):
            found.setdefault(m.group(1), path.name)
    return found


def main() -> int:
    log = pathlib.Path(sys.argv[1]).read_text()
    out = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else None
    block = log[log.find("Undefined symbols"):]
    undefined = re.findall(r'^  "([^"]+)", referenced from:', block, re.M)
    table = load_symbols()
    hand = hand_definitions()
    targets = []
    for sym in undefined:
        c_name = sym[1:] if sym.startswith("_") and "(" not in sym else None
        lift_name = c_name or sym.split("(", 1)[0]
        if lift_name in hand:
            print(f"LINKAGE   {sym}  <- defined in {hand[lift_name]} (linkage/signature differs from the declaration)")
            continue
        fun = re.match(r"FUN_00([0-9a-f]{6})", lift_name)
        if fun:
            vaddr = int(fun.group(1), 16) - GHIDRA_TO_VADDR
            print(f"MISSING   {sym}  -> raw {vaddr:#x}")
            targets.append((lift_name, vaddr))
            continue
        hits = table.get(lift_name)
        if not hits:
            print(f"UNKNOWN   {sym}")
            continue
        for vaddr, size, mangled in hits:
            print(f"MISSING   {sym}  -> raw {vaddr:#x} ({size} bytes) {mangled}")
        targets.append((lift_name, hits[0][0]))
    if out and targets:
        with out.open("w") as f:
            f.write("name\tentry\n")
            for name, vaddr in targets:
                f.write(f"{name}\t{vaddr + GHIDRA_TO_VADDR:#x}\n")
        print(f"wrote {len(targets)} targets to {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
