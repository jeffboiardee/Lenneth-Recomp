#!/usr/bin/env python3
"""usage: fixcodecall.py [--apply] [0xaddr ...]

ghidra_shim.h types Ghidra's untyped code pointer as `long (*)(...)`. On Apple arm64 a variadic call passes every
argument on the stack, but the callee (a typed lifted body or hand port) reads x0..x7 / s0..s7, so it sees garbage
(typically x0 = the address lift_resolve just returned). This rewrites
    ((code)lift_resolve((unsigned long)EXPR))(ARGS)
to
    lift_fcall((unsigned long)(EXPR), ARGS)
which casts the target to a non-variadic type deduced from the arguments (register convention). Without --apply only
counts. Without addresses, every generated body.
"""
import pathlib, sys

GEN = pathlib.Path(__file__).resolve().parents[2] / "native_port" / "lift" / "generated"
apply = "--apply" in sys.argv
addrs = [a for a in sys.argv[1:] if a.startswith("0x")]
files = [GEN / f"{a}.c" for a in addrs] if addrs else sorted(GEN.glob("0x*.c"))
HEAD = "((code)lift_resolve("


def balanced(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    return -1


total, changed = 0, []
for path in files:
    text = path.read_text()
    out, pos, n = [], 0, 0
    while True:
        i = text.find(HEAD, pos)
        if i < 0:
            break
        res_open = i + len("((code)lift_resolve")
        res_end = balanced(text, res_open)          # end of lift_resolve(...)
        if res_end < 0 or text[res_end:res_end + 1] != ")" or text[res_end + 1:res_end + 2] != "(":
            out.append(text[pos:i + len(HEAD)])
            pos = i + len(HEAD)
            continue
        target = text[res_open + 1:res_end - 1]
        args_open = res_end + 1
        args_end = balanced(text, args_open)
        args = text[args_open + 1:args_end - 1].strip()
        call = f"lift_fcall((unsigned long)({target}){', ' + args if args else ''})"
        out.append(text[pos:i] + call)
        pos = args_end
        n += 1
    out.append(text[pos:])
    if n:
        total += n
        changed.append(path.stem)
        if apply:
            path.write_text("".join(out))
print(f"fixcodecall: {total} variadic code-pointer calls in {len(changed)} files{' (applied)' if apply else ''}")
