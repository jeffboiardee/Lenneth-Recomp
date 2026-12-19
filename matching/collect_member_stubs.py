"""Collects member names that generated code calls on engine classes but the stub structs do not declare.

Run from the repo root after matching/lift_boot.py. Writes analysis/engine_member_stubs.tsv, which
matching/lift_boot.py reads to emit declaration-only member functions. Declarations take "...", so
call sites compile without knowing signatures; no bodies are provided.
"""

import glob
import re
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GENERATED = ROOT / "native_port/lift/generated"
OUT = ROOT / "analysis/engine_member_stubs.tsv"
CLANG = "/opt/homebrew/opt/llvm/bin/clang++"
MEMBER_ERROR = re.compile(r"no member named '(\w+)' in '(\w+)'")


def check(path: str) -> str:
    result = subprocess.run(
        [CLANG, "-std=c++14", "-I.", "-fsyntax-only", "-ferror-limit=0", "-x", "c++", path],
        capture_output=True,
        text=True,
        cwd=ROOT,
    )
    return result.stderr


def main() -> None:
    members: dict = defaultdict(set)
    files = sorted(glob.glob(str(GENERATED / "*.c")))
    with ThreadPoolExecutor(8) as pool:
        for stderr in pool.map(check, files):
            for member, owner in MEMBER_ERROR.findall(stderr):
                if member.startswith("lift_"):
                    continue
                members[owner].add(member)
    lines = ["owner\tmember"]
    for owner in sorted(members):
        for member in sorted(members[owner]):
            lines.append(f"{owner}\t{member}")
    OUT.write_text("\n".join(lines) + "\n")
    print(f"wrote {len(lines) - 1} members across {len(members)} owners to {OUT}")


if __name__ == "__main__":
    main()
