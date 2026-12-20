# Instruction-level differential test of asm2c: every instruction form in the game code is run natively (inline asm,
# arm64 host) and as its asm2c C translation on the same random registers, flags and memory; results must match.
# usage: python3 gen.py <outdir>; then compile chunk_*.cpp with main.cpp (see run.sh).
import re, sys, random
import os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, R + '/matching/loop')
import asm2c
OUT = sys.argv[1]
SKIP_OPS = re.compile(r'^(b|bl|blr|br|ret|cbz|cbnz|tbz|tbnz|adrp|adr|ldx.*|stx.*|ldax.*|stlx.*|ldadd.*|stadd.*|ldset.*|ldclr.*|ldeor.*|prfm|ldnp|stnp|mrs|msr|dmb|dsb|isb|svc|hint|nop|brk|udf|cas.*|swp.*|paci.*|auti.*|bti|clrex|yield|sys|tlbi|dc|ic|b\..*|ldxr.*|stxr.*)$')
BADREG = re.compile(r'\b([xw](18|29|30)|sp|wsp|lr|fp)\b')
lines = open(R + '/analysis/libMyGame_disasm.s').read().splitlines()
seen = {}
for l in lines:
    m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)$', l)
    if not m: continue
    a = int(m.group(1), 16)
    if not (0x2d8820 <= a < 0x8c7120): continue
    op, args = m.group(2), m.group(3).split('//')[0].strip()
    if SKIP_OPS.match(op) or BADREG.search(args): continue
    if re.match(r'(ld|st)', op):
        if '[' not in args: continue
        offs = [int(x, 0) for x in re.findall(r'#(-?0x[0-9a-f]+|-?\d+)', args)]
        if any(abs(x) > 3000 for x in offs): continue
    key = op + ' ' + re.sub(r'\b([xwvqdsbh])\d+\b', r'\1N', args)
    if key not in seen: seen[key] = []
    if len(seen[key]) < 2: seen[key].append((op, args))
tests = []
for key, insts in seen.items():
    for op, args in insts:
        fake = ['  1000:      \t%s\t%s' % (op, args), '  1004:      \tret']
        try:
            body = asm2c.translate(0x1000, 8, fake, {})
        except Exception as e:
            continue
        body = [b for b in body if 'return RET' not in b and not b.startswith('L_')]
        if any('lift_' in b and 'lift_f' not in b and 'lift_v' not in b and 'lift_lane' not in b and 'lift_set' not in b and 'lift_cnt' not in b and 'lift_sum' not in b and 'lift_d' not in b for b in body): continue
        tests.append((op, args, body))
print(len(seen), 'shapes', len(tests), 'tests', file=sys.stderr)
hdr = open(R + '/native_port/lift/generated/0x4e9c58.c').read().splitlines()
helpers = [h for h in hdr if h.startswith('static inline') or h.startswith('typedef unsigned __int128')]
NCH = 10
for c in range(NCH):
    o = ['#include <cstdint>', '#include <cstring>', '#include <cstdio>', '#include <cmath>'] + helpers + [
        'struct St { uint64_t x[31]; uint64_t nzcv; alignas(16) u128 v[32]; };',
        'extern "C" int run_one(const char *name, void (*nat)(St *), void (*cc)(St *), void (*su)(St *));', 'extern "C" St *g_st;', 'extern "C" unsigned char *g_buf;', 'extern "C" uint64_t rnd_small();']
    names = []
    for i, (op, args, body) in enumerate(tests):
        if i % NCH != c: continue
        ld = ['ldp x%d, x%d, [x30, #%d]' % (r, r + 1, 8 * r) for r in range(0, 18, 2)] + \
             ['ldr x19, [x30, #152]'] + ['ldp x%d, x%d, [x30, #%d]' % (r, r + 1, 8 * r) for r in range(20, 28, 2)] + ['ldr x28, [x30, #224]'] + \
             ['ldp q%d, q%d, [x30, #%d]' % (r, r + 1, 256 + 16 * r) for r in range(0, 32, 2)] + \
             ['ldr x0, [x30, #248]', 'msr nzcv, x0', 'ldr x0, [x30, #0]']
        stt = ['stp x%d, x%d, [x30, #%d]' % (r, r + 1, 8 * r) for r in range(0, 18, 2)] + \
              ['str x19, [x30, #152]'] + ['stp x%d, x%d, [x30, #%d]' % (r, r + 1, 8 * r) for r in range(20, 28, 2)] + ['str x28, [x30, #224]'] + \
              ['stp q%d, q%d, [x30, #%d]' % (r, r + 1, 256 + 16 * r) for r in range(0, 32, 2)] + \
              ['mrs x0, nzcv', 'str x0, [x30, #248]']
        asm = ['stp x29, x30, [sp, #-16]!', 'adrp x30, _g_st@PAGE', 'ldr x30, [x30, _g_st@PAGEOFF]'] + ld + [op + ' ' + args] + stt + ['ldp x29, x30, [sp], #16']
        clob = ','.join('"x%d"' % r for r in list(range(0, 18)) + list(range(19, 29))) + ',"x30",' + ','.join('"v%d"' % r for r in range(32))
        o.append('static void nat_%d(St *s) { g_st = s; asm volatile(%s ::: %s, "memory", "cc"); }' % (i, ' '.join('"%s\\n"' % a for a in asm), clob))
        o.append('static void cc_%d(St *s) { uint64_t x[31]; u128 v[32]; memcpy(x, s->x, sizeof x); memcpy(v, s->v, sizeof v);'
                 ' int fn = (s->nzcv >> 31) & 1, fz = (s->nzcv >> 30) & 1, fc = (s->nzcv >> 29) & 1, fv = (s->nzcv >> 28) & 1; uint64_t sp = 0; (void)sp;' % i)
        o += ['  ' + b for b in body]
        o.append('  memcpy(s->x, x, sizeof x); memcpy(s->v, v, sizeof v); s->nzcv = ((uint64_t)!!fn << 31) | ((uint64_t)!!fz << 30) | ((uint64_t)!!fc << 29) | ((uint64_t)!!fv << 28); }')
        mm = re.search(r'\[(x\d+)(?:,\s*([xw]\d+))?', args)
        setup = ''
        if mm:
            bn = int(mm.group(1)[1:]); setup = 's->x[%d] = (uint64_t)(g_buf + 4096);' % bn
            if mm.group(2): setup += ' s->x[%d] &= 0x3f;' % int(mm.group(2)[1:])
            if re.match(r'st', op) and re.search(r'\b[xw]%d\b' % bn, args.split('[')[0]): continue  # stores its own base pointer
            if mm.group(2) and int(mm.group(2)[1:]) == bn: continue
        o.append('static void su_%d(St *s) { %s }' % (i, setup))
        names.append((i, '%s %s' % (op, args)))
    o.append('extern "C" int chunk_%d() { int bad = 0;' % c)
    for i, nm in names:
        o.append('  bad += run_one("%s", nat_%d, cc_%d, su_%d);' % (nm.replace('"', '\\"'), i, i, i))
    o.append('  return bad; }')
    open('%s/chunk_%d.cpp' % (OUT, c), 'w').write('\n'.join(o) + '\n')
