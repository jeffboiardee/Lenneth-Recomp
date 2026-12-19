#!/usr/bin/env python3
"""Fix byte-typed DAT_ assignments: `DAT_xxxxxxxx = expr;` stores only 1 byte because DAT_ macros are
LIFT_DATA_AT (unsigned char lvalues). For each such statement, find the store width the original function
uses for that address (str/strh/strb via adrp+offset) and rewrite to `*(uintW_t *)&DAT_x = (uintW_t)(expr);`.
usage: datwidth.py <repo> [--apply] [files...]"""
import re, sys, os, bisect, glob
repo = sys.argv[1]; apply = '--apply' in sys.argv
files = [a for a in sys.argv[2:] if not a.startswith('--')]
R = repo
sz = {}
for l in open(R + '/analysis/elf_symbols.txt'):
    f = l.split()
    if len(f) >= 8 and f[3] == 'FUNC' and f[1] != '0000000000000000':
        sz.setdefault(int(f[1], 16), int(f[2]))
starts = sorted(sz)
lines = open(R + '/analysis/libMyGame_disasm.s').read().splitlines()
idx = {}
for k, l in enumerate(lines):
    m = re.match(r'\s*([0-9a-f]+):\s', l)
    if m: idx[int(m.group(1), 16)] = k

LOADS = {}
def widths_in(va0, va1):
    """addr -> set of store widths (bytes) in [va0, va1); loads go to LOADS[(va0, addr)] as (width, signed)."""
    page = {}; out = {}
    k = idx.get(va0)
    if k is None: return out
    while k < len(lines):
        m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)$', lines[k]); k += 1
        if not m: continue
        a = int(m.group(1), 16)
        if a >= va1: break
        op, args = m.group(2), m.group(3).split('//')[0]
        if op == 'adrp':
            mm = re.match(r'(x\d+),\s*0x([0-9a-f]+)', args)
            if mm: page[mm.group(1)] = int(mm.group(2), 16)
            continue
        if op == 'add':
            mm = re.match(r'(x\d+),\s*(x\d+),\s*#0x([0-9a-f]+)$', args.strip())
            if mm and mm.group(2) in page:
                page[mm.group(1)] = page[mm.group(2)] + int(mm.group(3), 16); continue
        if op in ('str', 'strh', 'strb', 'stur', 'sturh', 'sturb', 'stp'):
            mm = re.match(r'([wxsdqh]\w*|wzr|xzr),\s*(?:([wx]\w*|[wx]zr),\s*)?\[(x\d+)(?:,\s*#(-?0x[0-9a-f]+|-?\d+))?\]$', args.strip())
            if mm and mm.group(3) in page:
                addr = page[mm.group(3)] + (int(mm.group(4), 0) if mm.group(4) else 0)
                r = mm.group(1)
                w = 1 if op.endswith('b') else 2 if op.endswith('h') else (8 if r[0] in 'xd' else 4 if r[0] in 'ws' else 16 if r[0] == 'q' else 2)
                out.setdefault(addr, set()).add(w)
                if op == 'stp': out.setdefault(addr + w, set()).add(w)
        if op in ('ldr', 'ldrb', 'ldrh', 'ldrsw', 'ldrsb', 'ldrsh', 'ldur', 'ldurb', 'ldurh', 'ldursw'):
            mm = re.match(r'([wxsdq]\d+),\s*\[(x\d+)(?:,\s*#(-?0x[0-9a-f]+|-?\d+))?\]$', args.strip())
            if mm and mm.group(2) in page:
                addr = page[mm.group(2)] + (int(mm.group(3), 0) if mm.group(3) else 0)
                r = mm.group(1)
                w = 1 if op.endswith('b') else 2 if op.endswith('h') else 4 if op.endswith('sw') else (8 if r[0] in 'xd' else 4 if r[0] in 'ws' else 16)
                if r[0] in 'wx': LOADS.setdefault((va0, addr), set()).add((w, 's' in op[3:] or 'sw' in op))
                if mm.group(1) != mm.group(2): pass
                else: page.pop(mm.group(2)); continue
        # crude: any other write to a page register invalidates it
        mm = re.match(r'(x\d+),', args.strip())
        if mm and op not in ('str', 'strh', 'strb', 'stur', 'sturh', 'sturb', 'stp', 'cmp', 'tst', 'cbz', 'cbnz', 'tbz', 'tbnz') and mm.group(1) in page:
            page.pop(mm.group(1))
    return out

T = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t', 8: 'uint64_t'}
pat = re.compile(r'^(\s*)(_?DAT_([0-9a-f]+)) = (.*);(\s*(?://.*)?)$')
total = fixed = 0
if not files:
    files = glob.glob(R + '/native_port/lift/generated/*.c') + glob.glob(R + '/native_port/lift/*.cpp')
for fp in (files if '--reads' not in sys.argv else []):
    src = open(fp).read()
    if 'asm2c' in src[:400] or not re.search(r'^\s*_?DAT_[0-9a-f]+ = ', src, re.M): continue
    # function range(s): generated file name gives ghidra addr; hand ports name it in "@ 0x" comments or registrations
    gas = [int(x, 16) - 0x100000 for x in re.findall(r'@ 0x([0-9a-f]+)', src)]
    gas += [int(x, 16) for x in re.findall(r'lift_fn_register\s+\w+\((0x[0-9a-f]+)UL', src)]
    m = re.search(r'/0x([0-9a-f]+)\.c$', fp)
    if m: gas.append(int(m.group(1), 16) - 0x100000)
    wmap = {}
    for va in set(gas):
        n = sz.get(va)
        if n is None:
            i = bisect.bisect_right(starts, va)
            if i >= len(starts): continue
            n = starts[i] - va
        for a, ws in widths_in(va, va + n).items(): wmap.setdefault(a, set()).update(ws)
    out = []; changed = False
    for ln in src.split('\n'):
        mm = pat.match(ln)
        if mm:
            total += 1
            addr = int(mm.group(3), 16) - 0x100000
            ws = {w for w in wmap.get(addr, set()) if w <= 8}
            lit = re.fullmatch(r'0x([0-9a-f]+)', mm.group(4).strip())
            if not ws and lit and int(lit.group(1), 16) > 0xffffffff: ws = {8}
            if not ws:
                m1 = re.match(r'\*\(undefined(\d) \*\)', mm.group(4).strip()) or re.search(r'lift_load\(&%s, 0, (\d)\)' % mm.group(2), mm.group(4))
                if m1: ws = {int(m1.group(1))}
            if len(ws) == 1 and next(iter(ws)) > 1:
                w = next(iter(ws)); t = T[w]
                rhs = mm.group(4)
                if rhs.startswith('(decltype('):  # drop the byte-typed cast: find its balanced closing paren
                    d = 0
                    for j, ch in enumerate(rhs):
                        d += ch == '('; d -= ch == ')'
                        if d == 0: rhs = rhs[j + 1:].strip(); break
                new = '%s*(%s *)&%s = (%s)(%s);%s' % (mm.group(1), t, mm.group(2), t, rhs, mm.group(5))
                print('%s: %s  ->  %s' % (os.path.basename(fp), ln.strip()[:90], t))
                ln = new; changed = True; fixed += 1
            elif len(ws) != 1:
                print('%s: ?? %s widths=%s' % (os.path.basename(fp), ln.strip()[:90], sorted(ws)))
        out.append(ln)
    if changed and apply:
        open(fp, 'w').write('\n'.join(out))
print('total %d, fixed %d' % (total, fixed), file=sys.stderr)

# ---- reads: bare DAT_x rvalues become typed loads of the width (and signedness) the function's own ldr uses ----
if '--reads' in sys.argv:
    total = fixed = 0
    for fp in files:
        src = open(fp).read()
        if 'asm2c' in src[:600]: continue
        gas = [int(x, 16) - 0x100000 for x in re.findall(r'@ 0x([0-9a-f]+)', src)]
        gas += [int(x, 16) for x in re.findall(r'lift_fn_register\s+\w+\((0x[0-9a-f]+)UL', src)]
        m = re.search(r'/0x([0-9a-f]+)\.c$', fp)
        if m: gas.append(int(m.group(1), 16) - 0x100000)
        lmap = {}
        for va in set(gas):
            n = sz.get(va)
            if n is None:
                i = bisect.bisect_right(starts, va)
                if i >= len(starts): continue
                n = starts[i] - va
            widths_in(va, va + n)
            for (v0, a), ws in list(LOADS.items()):
                if v0 == va: lmap.setdefault(a, set()).update(ws)
            LOADS.clear()
        out = []; changed = False
        for ln in src.split('\n'):
            if ln.lstrip().startswith(('#', '//')) or 'LIFT_DATA_AT(' in ln and '#define' in ln: out.append(ln); continue
            def rep(mm):
                global total, fixed
                after = ln[mm.end():].lstrip(); before = ln[:mm.start()].rstrip()
                if after.startswith('=') and not after.startswith('=='): return mm.group(0)
                if before.endswith(('decltype(', 'sizeof(', 'sizeof')): return mm.group(0)
                total += 1
                ws = lmap.get(int(mm.group(2), 16) - 0x100000, set())
                if len({w for w, _ in ws}) != 1: return mm.group(0)
                w = next(iter(ws))[0]; sg = any(s_ for _, s_ in ws)
                if w == 1 and not sg: return mm.group(0)
                fixed += 1
                # 32/64-bit reads are signed (Ghidra's int/long; e.g. `-1 < DAT_x`); 16-bit follow ldrh/ldrsh
                return '(*(%s%d_t *)&%s)' % ('int' if sg or w >= 4 else 'uint', w * 8, mm.group(1))
            new = re.sub(r'(?<![&\w])(_?DAT_([0-9a-f]{8}))\b', rep, ln)
            if new != ln: changed = True; print('%s: %s' % (os.path.basename(fp), new.strip()[:140]))
            out.append(new)
        if changed and apply: open(fp, 'w').write('\n'.join(out))
    print('reads: total %d, fixed %d' % (total, fixed), file=sys.stderr)
