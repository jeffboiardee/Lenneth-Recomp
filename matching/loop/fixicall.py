#!/usr/bin/env python3
"""usage: fixicall.py [--apply] [0xaddr ...]

Ghidra drops the receiver of many virtual calls (callee prototype unknown), and the lifter prints them as a
zero-argument lift_icall:
    lift_icall((void *)(*(long *)*puVar3 + 0x328));
The slot is read from the receiver's own vtable, so the receiver is the expression whose first word is loaded.
This adds it as the first argument:
    lift_icall((void *)(*(long *)*puVar3 + 0x328), *puVar3);
Handled slot shapes: (*(long *)R + off) -> R, (**(long **)(E) + off) -> *(long **)(E). A virtual always takes `this`,
so passing it is never worse than passing nothing. Without --apply only counts. Without addresses, every body.
"""
import pathlib, re, sys

GEN = pathlib.Path(__file__).resolve().parents[2] / "native_port" / "lift" / "generated"
apply = "--apply" in sys.argv
addrs = [a for a in sys.argv[1:] if a.startswith("0x")]
files = [GEN / f"{a}.c" for a in addrs] if addrs else sorted(GEN.glob("0x*.c"))
HEAD = "lift_icall((void *)("


def balanced(s, i):
    """Index just past the parenthesised group starting at s[i] == '('."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    return -1


SIMPLE = r"\**\w+(?:\[\w+\])?"


def operand(r):
    """A receiver operand: a balanced (...) group, or an identifier with optional derefs and one subscript."""
    if r.startswith("("):
        if balanced(r, 0) != len(r):
            return None
        inner = re.match(r"^\(\(unsigned char \*\)(.+)\)$", r)
        return inner.group(1) if inner and balanced("(" + inner.group(1) + ")", 0) == len(inner.group(1)) + 2 else r
    return r if re.fullmatch(SIMPLE, r) else None


def receiver(slot):
    """slot is the text inside (void *)( ... ): '*(long *)R + off' -> R, '**(long **)E + off' -> *(long **)E."""
    m = re.match(r"^\*\*\(long \*\*\)(.+) \+ (0x[0-9a-f]+|\d+)$", slot)
    if m:
        e = m.group(1)
        if (e.startswith("(") and balanced(e, 0) == len(e)) or re.fullmatch(SIMPLE, e):
            return f"*(long **){e}"
        return None
    m = re.match(r"^\*\(long \*\)(.+) \+ (0x[0-9a-f]+|\d+)$", slot)
    if m:
        return operand(m.group(1))
    return None


total = fixed = 0
changed = []
for path in files:
    text = path.read_text()
    out, pos, n = [], 0, 0
    while True:
        i = text.find(HEAD, pos)
        if i < 0:
            break
        open_slot = i + len("lift_icall((void *)")
        end_slot = balanced(text, open_slot)
        if end_slot < 0:
            break
        after = text[end_slot:end_slot + 1]
        if after == ")":  # zero-argument call
            total += 1
            recv = receiver(text[open_slot + 1:end_slot - 1])
            if recv:
                out.append(text[pos:end_slot] + f", {recv}")
                pos = end_slot
                n += 1
                continue
        out.append(text[pos:end_slot])
        pos = end_slot
    out.append(text[pos:])
    if n:
        fixed += n
        changed.append(path.stem)
        if apply:
            path.write_text("".join(out))
print(f"fixicall: {total} zero-argument lift_icall, {fixed} with a recoverable receiver in {len(changed)} files"
      f"{' (applied)' if apply else ''}")
