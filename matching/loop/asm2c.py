"""usage: asm2c.py <ghidra_addr> [...]
Rewrites native_port/lift/generated/<ghidra_addr>.c from the disassembly for small straight-line functions
(static data initialisers such as X_initvars::init), where Ghidra's decompile is unreliable.

Each arm64 instruction becomes one C statement on an emulated register file (x[], v[], sp) with a local
stack. adrp/add constants are tracked at translate time and turned into host pointers (LIFT_DATA_AT) for
data addresses or kept as vaddrs for code, matching the data image convention. bl goes through lift_fcall,
except operator delete / free / __stack_chk_fail. Unsupported instructions abort translation with a message.
The function keeps its generated name and lift_fn_register line."""
import re, struct, sys
import os as _os
R = _os.path.dirname(_os.path.dirname(_os.path.dirname(_os.path.abspath(__file__))))
LO = 0x2d8820
DATA_LO = 0x8c7120  # .rodata onwards is in the data image as host memory; .text addresses stay vaddrs
DEM = {}

def load_syms():
    sz, byname = {}, {}
    for l in open(R + '/analysis/elf_symbols.txt'):
        f = l.split()
        if len(f) >= 8 and f[3] == 'FUNC' and f[1] != '0000000000000000':
            a = int(f[1], 16); sz.setdefault(a, int(f[2])); byname.setdefault(f[7], a)
    return sz, byname

class Unsupported(Exception): pass
_CUR = [0, '', '']  # the instruction being translated, for error messages

LIBC = {
    'malloc': 'malloc((size_t)x[0])', 'calloc': 'calloc((size_t)x[0], (size_t)x[1])', 'realloc': 'realloc((void *)x[0], (size_t)x[1])',
    'memset': 'memset((void *)x[0], (int)x[1], (size_t)x[2])', 'memcpy': 'memcpy((void *)x[0], (const void *)x[1], (size_t)x[2])',
    'memmove': 'memmove((void *)x[0], (const void *)x[1], (size_t)x[2])', 'memcmp': 'memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2])',
    'strlen': 'strlen((const char *)x[0])', 'strtoul': 'strtoul((const char *)x[0], (char **)x[1], (int)x[2])', 'strtol': 'strtol((const char *)x[0], (char **)x[1], (int)x[2])', 'strcmp': 'strcmp((const char *)x[0], (const char *)x[1])',
    'strncmp': 'strncmp((const char *)x[0], (const char *)x[1], (size_t)x[2])', 'strcpy': 'strcpy((char *)x[0], (const char *)x[1])',
    'strncpy': 'strncpy((char *)x[0], (const char *)x[1], (size_t)x[2])', 'strcat': 'strcat((char *)x[0], (const char *)x[1])',
    'strchr': 'strchr((const char *)x[0], (int)x[1])', 'strstr': 'strstr((const char *)x[0], (const char *)x[1])',
    # fortified (_FORTIFY_SOURCE) forms: the size argument is only a check, so the plain call does the same work
    '__strcat_chk': 'strcat((char *)x[0], (const char *)x[1])', '__strcpy_chk': 'strcpy((char *)x[0], (const char *)x[1])',
    '__strncat_chk': 'strncat((char *)x[0], (const char *)x[1], (size_t)x[2])', '__strncpy_chk': 'strncpy((char *)x[0], (const char *)x[1], (size_t)x[2])',
    '__memcpy_chk': 'memcpy((void *)x[0], (const void *)x[1], (size_t)x[2])', '__memmove_chk': 'memmove((void *)x[0], (const void *)x[1], (size_t)x[2])',
    '__memset_chk': 'memset((void *)x[0], (int)x[1], (size_t)x[2])', '__strlen_chk': 'strlen((const char *)x[0])',
    'strcasecmp': 'strcasecmp((const char *)x[0], (const char *)x[1])', 'strncasecmp': 'strncasecmp((const char *)x[0], (const char *)x[1], (size_t)x[2])',
    'strrchr': 'strrchr((const char *)x[0], (int)x[1])',
    # ctype (ASCII; the C locale on both platforms)
    'isalnum': 'isalnum((int)x[0])', 'isalpha': 'isalpha((int)x[0])', 'isdigit': 'isdigit((int)x[0])', 'isspace': 'isspace((int)x[0])',
    'isupper': 'isupper((int)x[0])', 'islower': 'islower((int)x[0])', 'toupper': 'toupper((int)x[0])', 'tolower': 'tolower((int)x[0])', 'ispunct': 'ispunct((int)x[0])',
    # one host thread runs the game: locks always succeed, pthread_once runs its routine the first time
    'pthread_mutex_lock': '0', 'pthread_mutex_unlock': '0', 'pthread_mutex_trylock': '0', 'pthread_self': '1',
    'pthread_once': '(*(int *)x[0] == 0 ? (*(int *)x[0] = 1, ((void (*)(void))lift_resolve(x[1]))(), 0) : 0)',
    # struct timeval on Android arm64: two 64-bit fields
    'gettimeofday': '({ struct timespec ts_; clock_gettime(CLOCK_REALTIME, &ts_); if (x[0]) { ((int64_t *)x[0])[0] = ts_.tv_sec; ((int64_t *)x[0])[1] = ts_.tv_nsec / 1000; } 0; })',
    'strerror': 'strerror((int)x[0])', 'fopen': 'fopen((const char *)x[0], (const char *)x[1])',
    'fwrite': 'fwrite((const void *)x[0], (size_t)x[1], (size_t)x[2], (FILE *)x[3])', 'fclose': 'fclose((FILE *)x[0])',
    'atoi': 'atoi((const char *)x[0])', '__android_log_print': '0 /* logcat output dropped */', 'time': 'time((time_t *)x[0])', 'localtime': 'localtime((const time_t *)x[0])', 'abs': 'abs((int)x[0])', 'rand': 'rand()', 'srand': '(srand((unsigned)x[0]), 0)', 'sincos': '(*(double *)x[0] = sin(lift_f64(v[0])), *(double *)x[1] = cos(lift_f64(v[0])), 0)', 'sincosf': '(*(float *)x[0] = sinf(lift_f32(v[0])), *(float *)x[1] = cosf(lift_f32(v[0])), 0)',
}

FLIBC = {n: (k, n) for n, k in (('sinf', 1), ('cosf', 1), ('tanf', 1), ('sqrtf', 1), ('atanf', 1), ('asinf', 1), ('acosf', 1),
                                    ('floorf', 1), ('ceilf', 1), ('roundf', 1), ('fabsf', 1), ('expf', 1), ('logf', 1),
                                    ('atan2f', 2), ('powf', 2), ('fmodf', 2), ('fminf', 2), ('fmaxf', 2))}

DLIBC = {n: (k, n) for n, k in (('sin', 1), ('cos', 1), ('tan', 1), ('sqrt', 1), ('atan', 1), ('asin', 1), ('acos', 1),
                                    ('floor', 1), ('ceil', 1), ('round', 1), ('fabs', 1), ('exp', 1), ('log', 1),
                                    ('atan2', 2), ('pow', 2), ('fmod', 2))}

HOST_IMPORTS = None
def host_imports():
    """PLT vaddrs that native_port/lift/host_symbols.cpp binds to host functions by name."""
    global HOST_IMPORTS
    if HOST_IMPORTS is None:
        HOST_IMPORTS = set(int(m, 16) for m in re.findall(r'lift_host_binding \w+\(0x([0-9a-f]+)UL', open(R + '/native_port/lift/host_symbols.cpp').read()))
    return HOST_IMPORTS

def bind_host_import(pltva, name):
    """Adds a host_symbols.cpp binding (dlsym by name at startup) for an import such as a GL entry point."""
    path = R + '/native_port/lift/host_symbols.cpp'
    with open(path, 'a') as f:
        f.write('static const lift_host_binding lift_host_%x(0x%xUL, "%s", nullptr);\n' % (pltva, pltva, name))
    host_imports().add(pltva)

def split_params(mangled):
    """Top-level parameter types of a mangled function, demangled, or None."""
    if mangled not in DEM:
        import subprocess
        DEM[mangled] = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt', mangled], capture_output=True, text=True).stdout.strip()
    d = DEM[mangled]
    if '(' not in d or not d.endswith(')') and not d.endswith(') const'): return None
    end = d.rindex(')'); depth = 0
    for i in range(end, -1, -1):
        if d[i] in ')>': depth += 1
        elif d[i] in '(<': depth -= 1
        if depth == 0 and d[i] == '(': start = i; break
    inner = d[start + 1:end]; out, depth, cur = [], 0, ''
    for ch in inner:
        if ch in '<(': depth += 1
        elif ch in '>)': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip() and cur.strip() != 'void': out.append(cur.strip())
    scope = d[:start].split('::')
    member = mangled.startswith('_ZN') and len(scope) >= 2 and scope[-2][:1].isupper() and scope[-2] != scope[-1]
    return (['this'] if member else []) + out

# Host-bound imports with integer arguments past x7: the 9th (the pixel pointer) is in the caller's first stack slot.
HOST_STACK_ARGS = {n: ('*(uint64_t *)(sp + 0)',) for n in ('glTexImage2D', 'glTexSubImage2D', 'glCompressedTexSubImage2D')}

def stack_args(mangled):
    """C expressions for integer arguments past x7 (Android passes them in 8-byte stack slots at sp), typed so the
    host callee (Apple arm64, natural-alignment stack packing) reads them where it expects them."""
    ps = split_params(mangled)
    if not ps: return []
    ints = [t for t in ps if t not in ('float', 'double') and t != '...']
    res = []
    for k, t in enumerate(ints[8:]):
        if re.match(r'(unsigned )?(int|short|char|bool)$', t) or t.startswith('en') and '*' not in t:
            res.append('*(int32_t *)(sp + %d)' % (8 * k))
        else:
            res.append('*(uint64_t *)(sp + %d)' % (8 * k))
    return res

def float_params(mangled):
    """Number of float parameters (passed in s0..) from the demangled signature; doubles are refused."""
    if mangled not in DEM:
        import subprocess
        DEM[mangled] = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-cxxfilt', mangled], capture_output=True, text=True).stdout.strip()
    d = DEM[mangled]
    if '(' not in d: return 0
    depth, start = 0, None
    for i in range(len(d) - 1, -1, -1):
        if d[i] == ')': depth += 1
        elif d[i] == '(':
            depth -= 1
            if depth == 0: start = i; break
    params = d[start + 1:d.rindex(')')]
    if params.rstrip().endswith('...'): return -1  # variadic: pass d0-d7 as doubles (AAPCS64 register varargs)
    if 'double' in params:  # mixed float/double parameters: their kinds in order, e.g. 'dfd'
        kinds = ''.join('d' if t == 'double' else 'f' for t in re.findall(r'(?:^|, )(float|double)(?=,|$)', params))
        if len(kinds) > 8: raise Unsupported('too many floating-point parameters in ' + d)
        return kinds
    return len(re.findall(r'(?:^|, )float(?=,|$)', params))

_SO = None
def so_read(va, n):
    """Bytes at a vaddr of a file-backed LOAD segment (the first maps file offset = vaddr, the second vaddr - 0x1000)."""
    global _SO
    if _SO is None: _SO = open(R + '/extracted/lib/arm64-v8a/libMyGame.so', 'rb').read()
    if va + n <= 0xa71a78: return _SO[va:va + n]
    if 0xa739a8 <= va and va + n <= 0xa739a8 + 0xa8518:  # second (RW, RELRO) LOAD segment: file offset = vaddr - 0x1000
        return _SO[va - 0x1000:va - 0x1000 + n]  # relative switch tables there carry no relocations
    raise Unsupported('jump table outside the file-backed segments')

def find_jump_tables(ins):
    """Compiler switch tables: cmp wI,#K; b.hi; adrp/add xT=table; adr xB,base; ldr{b,h,sw} wE,[xT,xI...]; add xD,xB,xE,(lsl|sxtw|sxth|sxtb) #s; br xD."""
    res = {}
    for k, (a, op, args) in enumerate(ins):
        if op != 'br': continue
        d = args.strip()
        win = ins[max(0, k - 24):k]
        add = next(((aa, oo, gg) for aa, oo, gg in reversed(win) if oo == 'add' and gg.split(',')[0].strip() == d), None)
        if not add: continue
        q = [t.strip() for t in add[2].split(',')]
        if len(q) < 3: continue
        breg, ereg = q[1], q[2]
        sh = int(re.search(r'#(\d+)', q[3]).group(1)) if len(q) > 3 and '#' in q[3] else 0
        adr = next((gg for aa, oo, gg in reversed(win) if oo == 'adr' and gg.split(',')[0].strip() == breg), None)
        ld = next(((oo, gg, aa) for aa, oo, gg in reversed(win) if oo in ('ldrb', 'ldrh', 'ldrsw', 'ldr', 'ldrsb', 'ldrsh')
                   and gg.split(',')[0].strip().lstrip('wx') == ereg.lstrip('wx')), None)
        if not adr or not ld: continue
        base = int(re.search(r'0x([0-9a-f]+)', adr).group(1), 16)
        mm = re.match(r'\s*\w+,\s*\[(\w+),\s*(\w+)', ld[1])
        if not mm: continue
        treg, ireg = mm.group(1), mm.group(2).lstrip('wx')
        # table address: adrp treg + add treg, treg, #lo
        # the table address and the bound are set up before the table load: registers reused between the load and
        # the br (ActionValkyrieSub reloads x9 and x8 from the GOT there) say nothing about the table
        kl = next(j for j in range(k - 1, -1, -1) if ins[j][0] == ld[2])
        tab = None; lo = 0
        for aa, oo, gg in reversed(ins[:kl]):
            g = [t.strip() for t in gg.split(',')]
            if oo == 'add' and g[0] == treg and g[1] == treg and g[2].startswith('#'): lo = int(g[2][1:], 0)
            elif oo == 'adrp' and g[0] == treg:
                tab = int(re.search(r'0x([0-9a-f]+)', g[1]).group(1), 16) + lo; break
        if tab is None: continue
        cnt = None; iregs = {ireg}
        for aa, oo, gg in reversed(ins[max(0, kl - 40):kl]):
            g = [t.strip() for t in gg.split(',')]
            if g and g[0].lstrip('wx') in iregs and ((oo == 'mov' and len(g) == 2) or (oo == 'and' and len(g) == 3 and g[2] in ('#0xffffffff', '#4294967295'))):
                iregs.add(g[1].lstrip('wx')); continue
            if oo == 'cmp' and g[0].lstrip('wx') in iregs and g[1].startswith('#'): cnt = int(g[1][1:], 0) + 1; break
            # the index is computed here (csel, cset, orr...): a cmp further back does not bound it
            if g and oo not in ('cmp', 'cmn', 'tst', 'ccmp', 'ccmn') and not oo.startswith(('st', 'b', 'cb', 'tb')) and re.match(r'[wx]\d+$', g[0]) and g[0].lstrip('wx') in iregs: break
        lo_f, hi_f = ins[0][0], ins[-1][0] + 4
        esz, sg = {'ldrb': (1, False), 'ldrsb': (1, True), 'ldrh': (2, False), 'ldrsh': (2, True), 'ldrsw': (4, True), 'ldr': (4, True)}[ld[0]]
        if cnt is None:  # no bounding cmp: take entries while they land inside the function (at most 256)
            tl = []
            for i in range(256):
                t = (base + (int.from_bytes(so_read(tab + i * esz, esz), 'little', signed=sg) << sh)) & 0xffffffffffffffff
                if not (lo_f <= t < hi_f): break
                tl.append(t)
            if not tl: continue
            res[a] = (int(d.lstrip('x')), tl); continue
        raw = so_read(tab, esz * cnt)
        tl = [(base + (int.from_bytes(raw[i * esz:(i + 1) * esz], 'little', signed=sg) << sh)) & 0xffffffffffffffff for i in range(cnt)]
        res[a] = (int(d.lstrip('x')), tl)
    return res

_ALL_INS = None
def _all_ins(lines):
    global _ALL_INS
    if _ALL_INS is None:
        _ALL_INS = {}
        for l in lines:
            m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)$', l)
            if m: _ALL_INS[int(m.group(1), 16)] = (m.group(2), m.group(3).split('//')[0].strip())
    return _ALL_INS

def translate(vaddr, size, lines, byname, callees=None):
    ins = []
    for l in lines:
        m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)$', l)
        if not m: continue
        a = int(m.group(1), 16)
        if vaddr <= a < vaddr + size:
            ins.append((a, m.group(2), m.group(3).split('//')[0].strip()))
    jtabs = find_jump_tables(ins)  # br address -> (dest reg index, [targets])
    # keep only instructions reachable from the entry (helpers placed after the function are not ours)
    at = {a: (op, args) for a, op, args in ins}
    # Linker-split chunks: a `b` out of the function to an address without a symbol whose code branches back into
    # the function (Set_MyFormation jumps to 0x5420b0, which loads x10 and jumps back to +0x10) is part of the
    # function, not a tail call (a call would lose every register but x0-x8).
    starts = set(byname.values())
    extra = set()
    def chunk_at(t):
        allat = _all_ins(lines)
        if t in starts or t not in allat: return None
        got, a = [], t
        while a in allat and len(got) < 64:
            op, args = allat[a]; got.append((a, op, args))
            if op in ('ret', 'br', 'b'): break
            a += 4
        for _, op, args in got:
            mm = re.search(r'0x([0-9a-f]+)', args.split(',')[-1]) if (op in ('b', 'cbz', 'cbnz', 'tbz', 'tbnz') or op.startswith('b.')) else None
            if mm and vaddr <= int(mm.group(1), 16) < vaddr + size: return got
        return None
    def inside(t):
        return vaddr <= t < vaddr + size or t in extra
    seen, work = set(), [vaddr]
    while work:
        a = work.pop()
        if a in seen or a not in at: continue
        seen.add(a); op, args = at[a]
        m = re.search(r'0x([0-9a-f]+)', args.split(',')[-1]) if (op in ('b', 'cbz', 'cbnz', 'tbz', 'tbnz') or op.startswith('b.')) else None
        if m and not inside(int(m.group(1), 16)) and op == 'b':
            got = chunk_at(int(m.group(1), 16))
            if got:
                for t3 in got:
                    extra.add(t3[0]); at[t3[0]] = (t3[1], t3[2]); ins.append(t3)
        if m and inside(int(m.group(1), 16)): work.append(int(m.group(1), 16))
        if a in jtabs: work.extend(jtabs[a][1])
        if op in ('ret', 'b', 'br'): continue
        work.append(a + 4)
    ins = sorted(set(t for t in ins if t[0] in seen))
    pos = {t[0]: k for k, t in enumerate(ins)}

    def returns_float(a):
        """True if code after the call at `a` reads s0/d0/v0 before writing it (a float/double result)."""
        k = pos[a] + 1; steps = 0; hops = 0
        while k < len(ins) and steps < 16:
            steps += 1
            op2, args2 = ins[k][1], ins[k][2]
            if op2 == 'b' and hops < 4:
                # an unconditional branch inside the function: keep scanning at its target (the call's float result
                # is read after a join, as in FLabel::setPositionFunc's getExPreOfsX)
                mb = re.match(r'\s*(?:0x)?([0-9a-f]+)', args2)
                if mb and int(mb.group(1), 16) in pos:
                    k = pos[int(mb.group(1), 16)]; hops += 1; continue
            if op2 == 'bl':
                # the next call takes a float first: s0, untouched since, is the result passed straight on
                # (getBackButtonXPos() feeding SetPos(float, float))
                mn = re.search(r'<([^>@+]+)', args2)
                try:
                    if mn and float_params(mn.group(1)) not in (0, -1): return True
                except Exception:
                    pass
                return False
            if op2 in ('blr', 'ret', 'b', 'br') or op2.startswith('b.') or op2 in ('cbz', 'cbnz', 'tbz', 'tbnz'):
                return False
            regs = re.findall(r"\b([bhsdqv]0)\b", args2)
            if regs:
                first = re.split(r',', args2)[0].strip()
                is_store = op2.startswith('st')
                if op2.startswith('ld') and re.search(r'\b[bhsdqv]0\b', args2.split('[')[0]):
                    return False  # a load (ldp s1, s0, [..] included) writes v0 before anything reads it
                if is_store or op2 in ('fcmp', 'fccmp') or not re.match(r"[bhsdqv]0\b", first): return True
                rest = args2[len(first):]
                if re.search(r'\b[sdqv]0\b', rest): return True
                return False
            k += 1
        return False

    def returns_double(a):
        """For a call whose result is a float register: True when the code after it reads d0 (a double, e.g. atof),
        not s0."""
        k = pos[a] + 1
        while k < len(ins) and k < pos[a] + 16:
            op2, args2 = ins[k][1], ins[k][2]
            # the registers read: every operand of a store or compare, the sources (after the first) otherwise
            srcs = args2 if op2.startswith('st') or op2 in ('fcmp', 'fccmp') else args2.split(',', 1)[1] if ',' in args2 else ''
            m = re.search(r'\b([sd])0\b', srcs)
            if m: return m.group(1) == 'd'
            if re.match(r'\s*[sd]0\b', args2): return False  # written first
            if ins[k][1] in ('bl', 'blr', 'ret', 'b', 'br'): return False
            k += 1
        return False

    def fret_kind(a):
        if not returns_float(a): return False
        return 'd' if returns_double(a) else True

    targets = set()
    for a, op, args in ins:
        if op in ('tbz', 'tbnz'):
            targets.add(int(re.search(r'0x([0-9a-f]+)', args.split(',')[-1]).group(1), 16)); continue
        if op in ('b', 'cbz', 'cbnz') or op.startswith('b.'):
            t = int(re.search(r'0x([0-9a-f]+)', args).group(1), 16)
            if not inside(t):
                if op == 'b' and '<' in args: continue  # tail call
                raise Unsupported('branch out of function at %x' % a)
            targets.add(t)
    for _, tl in jtabs.values(): targets.update(tl)
    out, track = [], {}

    def addr_c(va):
        if va == DATA_LO & ~0xfff:  # adrp page shared by the end of .text and the start of .rodata: data follows
            return '((uint64_t)&LIFT_DATA_AT(0x%xUL) - 0x%xULL)' % (DATA_LO, DATA_LO - va)
        return '(uint64_t)&LIFT_DATA_AT(0x%xUL)' % va if va >= DATA_LO else '0x%xULL' % va

    def reg(r):  # -> (kind, index, bits)
        r = r.strip()
        if r in ('sp', 'wsp'): return ('sp', 31, 64)
        if r in ('xzr', 'wzr'): return ('zr', 31, 64 if r[0] == 'x' else 32)
        m = re.match(r'([xwqdshb])(\d+)$', r)
        if not m: raise Unsupported('register %s in %s %s at %x' % (r, _CUR[1], _CUR[2], _CUR[0]))
        k = m.group(1); n = int(m.group(2))
        bits = {'x': 64, 'w': 32, 'q': 128, 'd': 64, 's': 32, 'h': 16, 'b': 8}[k]
        return ('x' if k in 'xw' else 'v', n, bits)

    def rd(r):
        k, n, b = reg(r)
        if k == 'zr': return '0ULL'
        if k == 'sp': return 'sp'
        if k == 'x':
            if n in track: return addr_c(track[n]) if b == 64 else '(uint32_t)' + addr_c(track[n])
            return 'x[%d]' % n if b == 64 else '(uint32_t)x[%d]' % n
        return 'v[%d]' % n if b == 128 else '(uint64_t)(v[%d] & 0x%xULL)' % (n, (1 << b) - 1)

    def wr(r, expr):
        k, n, b = reg(r)
        if k == 'zr': return
        if k == 'sp': out.append('  sp = %s;' % expr); return
        if k == 'x':
            track.pop(n, None)
            out.append('  x[%d] = %s;' % (n, expr if b == 64 else '(uint32_t)(%s)' % expr)); return
        out.append('  v[%d] = %s;' % (n, '(u128)(%s)' % expr if b == 128 else '(u128)(uint64_t)(%s)' % expr))

    def cond_c(op):
        c = {'eq': 'fz', 'ne': '!fz', 'hs': 'fc', 'cs': 'fc', 'lo': '!fc', 'cc': '!fc', 'mi': 'fn', 'pl': '!fn',
             'vs': 'fv', 'vc': '!fv', 'hi': '(fc && !fz)', 'ls': '(!fc || fz)', 'ge': '(fn == fv)', 'lt': '(fn != fv)',
             'gt': '(!fz && fn == fv)', 'le': '(fz || fn != fv)'}.get(op[2:])
        if not c: raise Unsupported(op)
        return c

    def set_sub_flags(a, b, bits, dest=None):
        t, st = ('uint64_t', 'int64_t') if bits == 64 else ('uint32_t', 'int32_t')
        out.append('  { %s a = (%s)(%s), b = (%s)(%s), r = a - b; fn = (%s)r < 0; fz = r == 0; fc = a >= b; fv = (%s)((a ^ b) & (a ^ r)) < 0;%s }'
                   % (t, t, a, t, b, st, st, (' x[%d] = (uint64_t)r;' % dest) if dest is not None else ''))
        if dest is not None: track.pop(dest, None)

    def set_add_flags(a, b, bits, dest=None):
        t, st = ('uint64_t', 'int64_t') if bits == 64 else ('uint32_t', 'int32_t')
        out.append('  { %s a = (%s)(%s), b = (%s)(%s), r = a + b; fn = (%s)r < 0; fz = r == 0; fc = r < a; fv = (%s)(~(a ^ b) & (a ^ r)) < 0;%s }'
                   % (t, t, a, t, b, st, st, (' x[%d] = (uint64_t)r;' % dest) if dest is not None else ''))
        if dest is not None: track.pop(dest, None)

    def fval(r):
        k, n, b = reg(r)
        return ('lift_f32(v[%d])' % n) if b == 32 else ('lift_f64(v[%d])' % n)

    def fset(r, expr):
        k, n, b = reg(r)
        out.append('  v[%d] = %s;' % (n, ('lift_fbits(%s)' if b == 32 else 'lift_dbits(%s)') % expr))

    def emit_call(target, nf, fret, note, extra=()):
        if isinstance(nf, str):  # typed float/double parameters: call directly (lift_call_args demotes doubles)
            xa = 'x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]' + ''.join(', ' + e for e in extra)
            xt = ', '.join(['uint64_t'] * 8 + [('int32_t' if 'int32' in e else 'uint64_t') for e in extra] + ['double' if k == 'd' else 'float' for k in nf])
            fa = ''.join(', %s(v[%d])' % ('lift_f64' if k == 'd' else 'lift_f32', i) for i, k in enumerate(nf))
            out.append('  lift_x8_pass = x[8]; lift_sp_pass = sp;')
            if fret: out.append('  v[0] = lift_fbits(((float (*)(%s))lift_resolve((unsigned long)(%s)))(%s%s));  // %s (float result)' % (xt, target, xa, fa, note))
            else: out.append('  { lift_x01 r_ = ((lift_x01 (*)(%s))lift_resolve((unsigned long)(%s)))(%s%s); x[0] = r_.a; x[1] = r_.b; }  // %s' % (xt, target, xa, fa, note))
            return
        fa = ''.join(', lift_f64(v[%d])' % k for k in range(8)) if nf == -1 else ''.join(', lift_f32(v[%d])' % k for k in range(8 if nf == -2 else nf))
        if isinstance(nf, int) and nf > 8:  # floats past s7 are on the stack, one 8-byte slot each (AAPCS64)
            if extra: raise Unsupported('integer and float stack arguments together')
            fa = ''.join(', lift_f32(v[%d])' % k for k in range(8)) + ''.join(
                ', ({ float f_; memcpy(&f_, (const void *)(sp + %d), 4); f_; })' % (8 * k) for k in range(nf - 8))
        xa = 'x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]'
        if extra and nf <= 0: xa += ''.join(', ' + e for e in extra)
        out.append('  lift_x8_pass = x[8]; lift_sp_pass = sp;')
        if fret == 'd':
            out.append('  v[0] = lift_dbits(lift_call_args<double>((unsigned long)(%s), %s%s));  // %s (double result)' % (target, xa, fa, note))
        elif fret:
            out.append('  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(%s), %s%s));  // %s (float result)' % (target, xa, fa, note))
        else:
            out.append('  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(%s), %s%s); x[0] = r_.a; x[1] = r_.b; }  // %s' % (target, xa, fa, note))

    def flush():
        for n, va in list(track.items()):
            out.append('  x[%d] = %s;' % (n, addr_c(va)))
        track.clear()

    def mem(arg):  # -> (addr_expr, writeback_stmt)
        mr = re.match(r'\[(\w+),\s*([xw]\d+)(?:,\s*(lsl|uxtw|sxtw|sxtx)(?:\s*#(\d+))?)?\]$', arg.strip())
        if mr:
            idx = rd(mr.group(2)); ext, sh = mr.group(3), int(mr.group(4) or '0')
            if ext == 'sxtw': idx = '(uint64_t)(int64_t)(int32_t)%s' % idx
            elif ext == 'uxtw': idx = '(uint64_t)(uint32_t)%s' % idx
            return '(%s + (%s << %d))' % (rd(mr.group(1)), idx, sh), None
        m = re.match(r'\[(\w+)(?:,\s*#(-?0x[0-9a-f]+|-?\d+))?\](!?)(?:,\s*#(-?0x[0-9a-f]+|-?\d+))?$', arg.strip())
        if not m: raise Unsupported('address ' + arg)
        base, off, pre, post = m.group(1), int(m.group(2) or '0', 0), m.group(3), m.group(4)
        k, n, _ = reg(base)
        if k == 'x' and n in track and not pre and not post:
            return addr_c(track[n] + off), None
        b = rd(base)
        if post: return b, (base, '%s + (%d)' % (b, int(post, 0)))
        if pre: return '%s + (%d)' % (b, off), (base, '%s + (%d)' % (b, off))
        return '(%s + (%d))' % (b, off) if off else b, None

    def shop(src, mod):  # second operand with its shift or extend: "#imm[, lsl #12]" or "reg[, lsl|lsr|asr|ror|uxt?|sxt? #n]"
        if src.startswith('#'):
            imm = int(src[1:], 0)
            if mod and mod.strip() == 'lsl #12': imm <<= 12
            elif mod: raise Unsupported('immediate modifier ' + mod)
            return '0x%xULL' % imm
        r = rd(src)
        if not mod: return r
        m = re.match(r'(lsl|lsr|asr|ror|uxtb|uxth|uxtw|sxtb|sxth|sxtw|uxtx|sxtx)(?: #(\d+))?$', mod.strip())
        if not m: raise Unsupported('operand modifier ' + mod)
        sh = int(m.group(2) or '0'); w = reg(src)[2]
        ext = {'uxtb': '(uint64_t)(uint8_t)%s', 'uxth': '(uint64_t)(uint16_t)%s', 'uxtw': '(uint64_t)(uint32_t)%s',
               'sxtb': '(uint64_t)(int64_t)(int8_t)%s', 'sxth': '(uint64_t)(int64_t)(int16_t)%s',
               'sxtw': '(uint64_t)(int64_t)(int32_t)%s', 'uxtx': '%s', 'sxtx': '%s'}
        if m.group(1) in ext: return '(%s << %d)' % (ext[m.group(1)] % r, sh)
        if m.group(1) == 'lsl': e = '(%s << %d)' % (r, sh)
        elif m.group(1) == 'lsr': e = '(%s >> %d)' % (r, sh)
        elif m.group(1) == 'asr': e = '(uint64_t)((int%d_t)%s >> %d)' % (w, r, sh)
        else: e = '(uint64_t)((uint%d_t)%s >> %d | (uint%d_t)%s << %d)' % (w, r, sh, w, r, (w - sh) % w)
        return '(uint64_t)(uint32_t)%s' % e if w == 32 else e

    def split_args(s):
        parts, depth, cur = [], 0, ''
        for ch in s:
            if ch == '[': depth += 1
            if ch == ']': depth -= 1
            if ch == ',' and depth == 0: parts.append(cur.strip()); cur = ''; continue
            cur += ch
        parts.append(cur.strip()); return parts

    for a, op, args in ins:
        _CUR[:] = [a, op, args]
        if a in targets:
            flush(); out.append('L_%x:;' % a)
        p = split_args(args)
        op = {'ldarb': 'ldrb', 'ldarh': 'ldrh', 'ldar': 'ldr', 'ldapr': 'ldr', 'stlrb': 'strb', 'stlrh': 'strh', 'stlr': 'str'}.get(op, op)
        me2 = re.match(r'v(\d+)\.([bhsd])\[(\d+)\]$', p[0].strip()) if op in ('mov', 'ins') and len(p) == 2 else None
        ms2 = re.match(r'v(\d+)\.([bhsd])\[(\d+)\]$', p[1].strip()) if me2 else None
        if me2 and ms2 and me2.group(2) == ms2.group(2):  # element to element
            ew = {'b': 8, 'h': 16, 's': 32, 'd': 64}[me2.group(2)]; mk = (1 << ew) - 1
            out.append('  { u128 e_ = (v[%s] >> %d) & (u128)0x%xULL; v[%s] = (v[%s] & ~((u128)0x%xULL << %d)) | (e_ << %d); }  // %s'
                       % (ms2.group(1), ew * int(ms2.group(3)), mk, me2.group(1), me2.group(1), mk, ew * int(me2.group(3)), ew * int(me2.group(3)), op))
            continue
        if op in ('mov', 'ins') and len(p) == 2 and re.match(r'v\d+\.s\[\d\]$', p[0]):
            n, lane = map(int, re.match(r'v(\d+)\.s\[(\d)\]$', p[0]).groups())
            mm = re.match(r'v(\d+)\.s\[(\d)\]$', p[1])
            src = '(uint32_t)(v[%s] >> (32 * %s))' % mm.groups() if mm else '(uint32_t)%s' % rd(p[1])
            out.append('  v[%d] = (v[%d] & ~((u128)0xffffffffULL << %d)) | ((u128)%s << %d);' % (n, n, 32 * lane, src, 32 * lane)); continue
        if op in ('mov', 'umov') and len(p) == 2 and re.match(r'[wx]\d+$', p[0]) and re.match(r'v\d+\.s\[\d\]$', p[1]):
            wr(p[0], '(uint32_t)(v[%s] >> (32 * %s))' % re.match(r'v(\d+)\.s\[(\d)\]$', p[1]).groups()); continue
        if op == 'adrp':
            k, n, _ = reg(p[0]); track[n] = int(re.search(r'0x([0-9a-f]+)', p[1]).group(1), 16); continue
        if op in ('add', 'sub') and len(p) >= 3 and p[2].startswith('#'):
            imm = int(p[2][1:], 0)
            if len(p) == 4 and p[3] == 'lsl #12': imm <<= 12
            if op == 'sub': imm = -imm
            k, n, _ = reg(p[1])
            if k == 'x' and n in track and reg(p[0])[0] == 'x':
                d = reg(p[0])[1]; track[d] = track[n] + imm; continue
            wr(p[0], '%s + (%d)' % (rd(p[1]), imm)); continue
        m = op == 'movi' and re.match(r'v(\d+)\.2d,\s*#(0x[0-9a-f]+|\d+)$', args.strip())
        if m:
            imm_ = int(m.group(2), 0); out.append('  v[%s] = ((u128)0x%xULL << 64) | (u128)0x%xULL;' % (m.group(1), imm_, imm_)); continue
        if op == 'movi' and '.2d' in p[0] and p[1] == '#0xffffffffffffffff':
            out.append('  v[%d] = ~(u128)0;' % int(p[0][1:].split('.')[0])); continue
        m = re.match(r'v(\d+)\.s\[([0-3])\]$', p[0]) if op in ('mov', 'ins') and re.match(r'[wx]', p[1].strip()) else None
        if m:
            n, lane = int(m.group(1)), int(m.group(2))
            out.append('  v[%d] = (v[%d] & ~((u128)0xffffffffULL << %d)) | ((u128)(uint32_t)%s << %d);' % (n, n, 32 * lane, rd(p[1]), 32 * lane))
            continue
        m = re.match(r'v(\d+)\.(2d|4s|2s|8h|4h|16b|8b)$', p[0]) if op in ('usra', 'ssra') and len(p) == 3 and p[2].startswith('#') else None
        if m:  # shift each lane right (unsigned / signed) and add it to the destination lane
            n = int(m.group(1)); src = int(p[1].strip()[1:].split('.')[0]); sh = int(p[2][1:], 0)
            ew, cnt = {'2d': (64, 2), '4s': (32, 4), '2s': (32, 2), '8h': (16, 8), '4h': (16, 4), '16b': (8, 16), '8b': (8, 8)}[m.group(2)]
            mk = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1
            sx = '(uint64_t)((int64_t)e >> %d)' % sh if ew == 64 else '(uint64_t)((int64_t)(int%d_t)e >> %d)' % (ew, sh)
            o = ('(%s >= 64 ? 0 : e >> %d)' % (sh, sh)) if op == 'usra' else sx
            out.append('  { u128 a_ = v[%d], d_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t e = (uint64_t)(a_ >> (%d * i)) & 0x%xULL; uint64_t dd = (uint64_t)(d_ >> (%d * i)) & 0x%xULL; uint64_t o = dd + %s; r_ |= (u128)(o & 0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (src, n, cnt, ew, mk, ew, mk, o, mk, ew, n, op))
            continue
        m = re.match(r'v(\d+)\.(8h|4h|16b|8b)$', p[0]) if op in ('shl', 'ushr', 'sshr') and len(p) == 3 and p[2].startswith('#') else None
        if m:  # 8/16-bit lanes
            n = int(m.group(1)); src = int(p[1].strip()[1:].split('.')[0]); sh = int(p[2][1:], 0)
            ew, cnt = {'8h': (16, 8), '4h': (16, 4), '16b': (8, 16), '8b': (8, 8)}[m.group(2)]
            o = {'shl': 'e << %d' % sh, 'ushr': 'e >> %d' % sh, 'sshr': '(uint64_t)((int64_t)(int%d_t)e >> %d)' % (ew, sh)}[op]
            out.append('  { u128 a_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t e = (uint64_t)(a_ >> (%d * i)) & 0x%xULL; uint64_t o = %s; r_ |= (u128)(o & 0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (src, cnt, ew, (1 << ew) - 1, o, (1 << ew) - 1, ew, n, op))
            continue
        m = re.match(r'v(\d+)\.(2s|4s|2d)$', p[0]) if op in ('shl', 'ushr', 'sshr') and len(p) == 3 and p[2].startswith('#') else None
        if m:
            n = int(m.group(1)); src = int(p[1].strip()[1:].split('.')[0]); sh = int(p[2][1:], 0)
            ew, cnt = (64, 2) if m.group(2) == '2d' else (32, 2 if m.group(2) == '2s' else 4)
            out.append('  v[%d] = lift_vshift(v[%d], %d, %d, %d, %d);  // %s' % (n, src, {'shl': 0, 'ushr': 1, 'sshr': 2}[op], ew, cnt, sh, op))
            continue
        m = re.match(r'v(\d+)\.d\[([01])\]$', p[0]) if op in ('mov', 'ins') else None
        if m:
            n, lane = int(m.group(1)), int(m.group(2))
            if lane: out.append('  v[%d] = (v[%d] & (u128)0xffffffffffffffffULL) | ((u128)%s << 64);' % (n, n, rd(p[1])))
            else: out.append('  v[%d] = (v[%d] & ~(u128)0xffffffffffffffffULL) | (u128)%s;' % (n, n, rd(p[1])))
            continue
        if op in ('add', 'sub') and len(p) >= 3 and not p[2].startswith('#') and not p[0].strip().startswith('v'):
            rhs = rd(p[2])
            if len(p) == 4:
                m = re.match(r'(lsl|lsr|asr|uxtb|uxth|uxtw|sxtb|sxth|sxtw|uxtx|sxtx)(?: #(\d+))?$', p[3])
                if not m: raise Unsupported('%s %s' % (op, args))
                sh = m.group(2) or '0'
                ext = {'uxtb': '(uint64_t)(uint8_t)%s', 'uxth': '(uint64_t)(uint16_t)%s', 'uxtw': '(uint64_t)(uint32_t)%s',
                       'sxtb': '(uint64_t)(int64_t)(int8_t)%s', 'sxth': '(uint64_t)(int64_t)(int16_t)%s',
                       'sxtw': '(uint64_t)(int64_t)(int32_t)%s', 'uxtx': '%s', 'sxtx': '%s'}
                if m.group(1) in ext: rhs = '(%s << %s)' % (ext[m.group(1)] % rhs, sh)
                else: rhs = {'lsl': '(%s << %s)', 'lsr': '(%s >> %s)', 'asr': '(uint64_t)((%s)%%s >> %%s)' % ('int32_t' if p[2].strip().startswith('w') else 'int64_t')}[m.group(1)] % (rhs, sh)  # a w operand shifts as 32-bit signed
            wr(p[0], '%s %s %s' % (rd(p[1]), '+' if op == 'add' else '-', rhs)); continue
        LW = {'b': 8, 'h': 16, 's': 32, 'd': 64}
        mlane_d = re.match(r'v(\d+)\.([bhd])\[(\d+)\]$', p[0].strip()) if p else None
        mlane_s = re.match(r'v(\d+)\.([bhsd])\[(\d+)\]$', p[1].strip()) if len(p) > 1 else None
        if op in ('mov', 'ins') and len(p) == 2 and mlane_d:  # generic lane access: insert
            n, w, i = int(mlane_d.group(1)), LW[mlane_d.group(2)], int(mlane_d.group(3))
            src = '(uint64_t)(v[%s] >> %d)' % (mlane_s.group(1), LW[mlane_s.group(2)] * int(mlane_s.group(3))) if mlane_s else rd(p[1])
            mask = (1 << w) - 1
            out.append('  v[%d] = (v[%d] & ~((u128)0x%xULL << %d)) | ((u128)((uint64_t)(%s) & 0x%xULL) << %d);' % (n, n, mask, w * i, src, mask, w * i)); continue
        if op in ('umov', 'smov', 'mov') and len(p) == 2 and mlane_s and re.match(r'[wx]\d+$', p[0].strip()):
            w, i = LW[mlane_s.group(2)], int(mlane_s.group(3))
            e = '(uint64_t)(v[%s] >> %d) & 0x%xULL' % (mlane_s.group(1), w * i, (1 << w) - 1)
            if op == 'smov': e = '(uint64_t)(int64_t)(int%d_t)(%s)' % (w, e)
            wr(p[0], e); continue
        if op == 'dup' and len(p) == 2 and mlane_s and re.match(r'v\d+\.(8b|16b|4h|8h|2s|4s|2d)$', p[0].strip()):
            w, i = LW[mlane_s.group(2)], int(mlane_s.group(3)); tot = 64 if p[0].strip().split('.')[1] in ('8b', '4h', '2s') else 128
            out.append('  { uint64_t e = (uint64_t)(v[%s] >> %d) & 0x%xULL; u128 r = 0; for (int k = 0; k < %d; ++k) r |= (u128)e << (%d * k); v[%s] = r; }' % (mlane_s.group(1), w * i, (1 << w) - 1 if w < 64 else 0xffffffffffffffff, tot // w, w, p[0].strip()[1:].split('.')[0])); continue
        if op in ('mov', 'ins', 'dup') and len(p) == 2 and ('.s[' in p[0] or '.s[' in p[1]) and '.2s' not in p[0] and '.4s' not in p[0]:  # lane moves
            ms = re.match(r'v(\d+)\.s\[(\d)\]$', p[1].strip())
            src = '(uint32_t)(v[%s] >> (32 * %s))' % ms.groups() if ms else '(uint32_t)%s' % rd(p[1])
            md = re.match(r'v(\d+)\.s\[(\d)\]$', p[0].strip())
            if md:
                n, lane = int(md.group(1)), int(md.group(2))
                out.append('  v[%d] = (v[%d] & ~((u128)0xffffffffULL << %d)) | ((u128)%s << %d);' % (n, n, 32 * lane, src, 32 * lane))
            elif re.match(r's\d+$', p[0]): out.append('  v[%d] = (u128)%s;' % (int(p[0][1:]), src))
            else: wr(p[0], src)
            continue
        if op == 'mov':
            if p[1].startswith('#'): wr(p[0], '0x%xULL' % (int(p[1][1:], 0) & 0xffffffffffffffff))
            elif '.16b' in p[0]: out.append('  v[%d] = v[%d];' % (int(p[0][1:].split('.')[0]), int(p[1][1:].split('.')[0])))
            else: wr(p[0], rd(p[1]))
            continue
        if op == 'movk':
            sh = int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0
            imm = int(p[1][1:], 0); k, n, b = reg(p[0])
            wr(p[0], '(%s & ~0x%xULL) | 0x%xULL' % (rd(p[0]), 0xffff << sh, imm << sh)); continue
        if op == 'movi' and re.match(r'd\d+$', p[0]):
            out.append('  v[%d] = (u128)0x%xULL;' % (reg(p[0])[1], int(p[1][1:], 0))); continue
        if op == 'movi' and ('.4s' in p[0] or '.2s' in p[0]):
            imm = int(p[1][1:], 0) << (int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0)
            msl = re.search(r'msl #(\d+)', args)  # shifting ones in
            if msl: imm = (int(p[1][1:], 0) << int(msl.group(1))) | ((1 << int(msl.group(1))) - 1)
            lane = imm & 0xffffffff; q = lane * 0x0000000100000001
            out.append('  v[%d] = ((u128)0x%xULL << 64) | 0x%xULL;' % (int(p[0][1:].split('.')[0]), q if '.4s' in p[0] else 0, q)); continue
        if op == 'mvni' and re.search(r'\.(8h|4h|4s|2s)$', p[0]) and p[1].startswith('#'):  # NOT (imm << lsl), or msl
            ew = 16 if re.search(r'\.(8h|4h)$', p[0]) else 32
            imm = int(p[1][1:], 0) << (int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0)
            msl = re.search(r'msl #(\d+)', args)
            if msl: imm = (int(p[1][1:], 0) << int(msl.group(1))) | ((1 << int(msl.group(1))) - 1)
            lane = ~imm & ((1 << ew) - 1)
            q = 0
            for i_ in range(64 // ew): q |= lane << (ew * i_)
            full = re.search(r'\.(8h|4s)$', p[0]) is not None
            out.append('  v[%d] = ((u128)0x%xULL << 64) | 0x%xULL;' % (int(p[0][1:].split('.')[0]), q if full else 0, q)); continue
        if op == 'movi' and re.search(r'\.(8h|4h)$', p[0]) and p[1].startswith('#'):  # 16-bit lanes, optional lsl #8
            lane = (int(p[1][1:], 0) << (int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0)) & 0xffff
            q = lane * 0x0001000100010001
            out.append('  v[%d] = ((u128)0x%xULL << 64) | 0x%xULL;' % (int(p[0][1:].split('.')[0]), q if '.8h' in p[0] else 0, q)); continue
        if op == 'movi' and re.search(r'\.(16b|8b)$', p[0]) and p[1].startswith('#'):
            q = (int(p[1][1:], 0) & 0xff) * 0x0101010101010101
            hi = q if '.16b' in p[0] else 0
            out.append('  v[%d] = ((u128)0x%xULL << 64) | 0x%xULL;' % (int(p[0][1:].split('.')[0]), hi, q)); continue
        if op == 'movi':
            if not re.match(r'#0+$', p[1].replace('0x', '')) and p[1] not in ('#0', '#0x0'): raise Unsupported('movi ' + args)
            out.append('  v[%d] = 0;' % int(p[0][1:].split('.')[0])); continue
        if op == 'adr':
            wr(p[0], '0x%xULL' % int(re.search(r'0x([0-9a-f]+)', p[1]).group(1), 16)); continue
        if op == 'mrs':
            wr(p[0], '(uint64_t)lift_tls'); continue
        if op in ('ldr', 'ldur', 'ldrb', 'ldrh', 'ldurb', 'ldurh', 'str', 'stur', 'strb', 'strh', 'sturb', 'sturh'):
            k, n, b = reg(p[0])
            if op.endswith('b'): b = 8
            elif op.endswith('h') and op not in ('str', 'ldr'): b = 16
            ad, wb = mem(','.join(p[1:]))
            nbytes = b // 8
            if op.startswith('ld'):
                t = 'u128' if nbytes == 16 else 'uint%d_t' % b
                out.append('  { %s t = 0; memcpy(&t, (const void *)(%s), %d); ' % (t, ad, nbytes))
                out[-1] += ('x[%d] = (uint64_t)t; }' % n if k == 'x' else '(void)t; }' if k == 'zr' else 'v[%d] = (u128)t; }' % n)  # a zr load only touches memory
                track.pop(n, None) if k == 'x' else None
            else:
                t = 'u128' if nbytes == 16 else 'uint%d_t' % b
                out.append('  { %s t = (%s)(%s); memcpy((void *)(%s), &t, %d); }' % (t, t, rd(p[0]), ad, nbytes))
            if wb: wr(wb[0], wb[1])
            continue
        if op == 'ldpsw':
            ad, wb = mem(','.join(p[2:]))
            ov = re.search(r'x\[%d\](?!\d)' % reg(p[0])[1], ad)  # first destination is also the base: take the address before loading
            if ov: out.append('  { const uint64_t pa_ = (uint64_t)(%s);' % ad); ad = 'pa_'
            for j, r in enumerate(p[:2]):
                out.append('  { int32_t t = 0; memcpy(&t, (const void *)((%s) + %d), 4); x[%d] = (uint64_t)(int64_t)t; }' % (ad, 4 * j, reg(r)[1]))
                track.pop(reg(r)[1], None)
            if ov: out.append('  }')
            if wb: wr(wb[0], wb[1])
            continue
        if op in ('ldp', 'stp'):
            k, n, b = reg(p[0]); nbytes = b // 8
            ad, wb = mem(','.join(p[2:]))
            t = 'u128' if nbytes == 16 else 'uint%d_t' % b
            ov = op == 'ldp' and k == 'x' and re.search(r'x\[%d\](?!\d)' % n, ad)  # first destination is also the base
            if ov: out.append('  { const uint64_t pa_ = (uint64_t)(%s);' % ad); ad = 'pa_'
            for j, r in enumerate(p[:2]):
                if op == 'ldp':
                    kk, nn, _ = reg(r)
                    out.append('  { %s t = 0; memcpy(&t, (const void *)((%s) + %d), %d); %s }' % (t, ad, j * nbytes, nbytes,
                               ('x[%d] = (uint64_t)t;' % nn) if kk == 'x' else ('v[%d] = (u128)t;' % nn) if kk == 'v' else ''))
                    if kk == 'x': track.pop(nn, None)
                else:
                    out.append('  { %s t = (%s)(%s); memcpy((void *)((%s) + %d), &t, %d); }' % (t, t, rd(r), ad, j * nbytes, nbytes))
            if ov: out.append('  }')
            if wb: wr(wb[0], wb[1])
            continue
        if op == 'fmov':
            d = p[0]
            if '.4s' in d or '.2s' in d:
                bits = struct.unpack('<I', struct.pack('<f', float(p[1][1:])))[0]; q = bits * 0x100000001
                out.append('  v[%d] = ((u128)0x%xULL << 64) | 0x%xULL;' % (int(d[1:].split('.')[0]), q if '.4s' in d else 0, q)); continue
            if p[1].startswith('#'):
                if d[0] == 's': bits = struct.unpack('<I', struct.pack('<f', float(p[1][1:])))[0]
                else: bits = struct.unpack('<Q', struct.pack('<d', float(p[1][1:])))[0]
                wr(d, '0x%xULL' % bits); continue
            wr(d, rd(p[1])); continue
        if op == 'dup' and '.2d' in p[0]:
            n = int(p[0][1:].split('.')[0]); out.append('  v[%d] = ((u128)%s << 64) | (u128)%s;' % (n, rd(p[1]), rd(p[1]))); continue
        if op == 'movi' and '.2d' in p[0] and p[1] == '#0xffffffffffffffff':
            out.append('  v[%d] = ~(u128)0;' % int(p[0][1:].split('.')[0])); continue
        if op in ('orr', 'and', 'eor', 'bic') and len(p) == 3 and re.search(r'\.(16b|8b)$', p[0]):
            vn = [int(t[1:].split('.')[0]) for t in p]
            c = {'orr': '|', 'and': '&', 'eor': '^', 'bic': '& ~'}[op]
            mask = '' if '.16b' in p[0] else ' & (u128)0xffffffffffffffffULL'
            out.append('  v[%d] = (v[%d] %s v[%d])%s;' % (vn[0], vn[1], c, vn[2], mask)); continue
        if op in ('orr', 'and', 'eor') and p[2].startswith('#'):
            c = {'orr': '|', 'and': '&', 'eor': '^'}[op]
            wr(p[0], '%s %s 0x%xULL' % (rd(p[1]), c, int(p[2][1:], 0))); continue
        if op in ('orr', 'and', 'eor') and len(p) == 3 and not p[1].startswith('#'):
            c = {'orr': '|', 'and': '&', 'eor': '^'}[op]
            wr(p[0], '%s %s %s' % (rd(p[1]), c, rd(p[2]))); continue
        if op in ('orr', 'and', 'eor', 'bic', 'orn', 'eon') and len(p) == 4 and not p[2].startswith('#'):
            m = re.match(r'(lsl|lsr|asr|ror) #(\d+)$', p[3])
            if not m: raise Unsupported('%s %s' % (op, args))
            w = reg(p[2])[2]; sh = int(m.group(2)); r2 = rd(p[2])
            if m.group(1) == 'lsl': rhs = '(%s << %d)' % (r2, sh)
            elif m.group(1) == 'lsr': rhs = '(%s >> %d)' % (r2, sh)
            elif m.group(1) == 'asr': rhs = '(uint64_t)((int%d_t)%s >> %d)' % (w, r2, sh)
            else: rhs = '((uint%d_t)%s >> %d | (uint%d_t)%s << %d)' % (w, r2, sh, w, r2, (w - sh) % w)
            if w == 32: rhs = '(uint64_t)(uint32_t)%s' % rhs
            if op in ('bic', 'orn', 'eon'): rhs = '~%s' % rhs
            c = {'orr': '|', 'and': '&', 'eor': '^', 'bic': '&', 'orn': '|', 'eon': '^'}[op]
            wr(p[0], '%s %s %s' % (rd(p[1]), c, rhs)); continue
        if op in ('subs', 'adds'):
            rhs = shop(p[2], p[3] if len(p) > 3 else None)
            d = reg(p[0]); dest = d[1] if d[0] == 'x' else None
            (set_sub_flags if op == 'subs' else set_add_flags)(rd(p[1]), rhs, reg(p[1])[2], dest)
            if d[0] == 'x' and d[2] == 32: out.append('  x[%d] = (uint32_t)x[%d];' % (dest, dest))
            continue
        if op in ('tbz', 'tbnz'):
            bit = int(p[1][1:], 0); t = int(re.search(r'0x([0-9a-f]+)', p[2]).group(1), 16)
            flush(); out.append('  if (((%s >> %d) & 1) %s 0) goto L_%x;' % (rd(p[0]), bit, '==' if op == 'tbz' else '!=', t)); continue
        if op in ('cmp', 'cmn'):
            rhs = shop(p[1], p[2] if len(p) > 2 else None)
            (set_sub_flags if op == 'cmp' else set_add_flags)(rd(p[0]), rhs, reg(p[0])[2]); continue
        if op == 'bics' and len(p) == 3 and not p[2].startswith('#'):  # flags from a & ~b; zr destination discards
            bits = reg(p[1])[2]; t, st = ('uint64_t', 'int64_t') if bits == 64 else ('uint32_t', 'int32_t')
            zr = p[0] in ('wzr', 'xzr')
            out.append('  { %s r = (%s)(%s) & ~(%s)(%s); fn = (%s)r < 0; fz = r == 0; fc = 0; fv = 0;%s }' % (t, t, rd(p[1]), t, rd(p[2]), st,
                       '' if zr else ' x[%d] = (uint64_t)r;' % reg(p[0])[1]))
            if not zr: track.pop(reg(p[0])[1], None)
            continue
        if op in ('tst', 'ands'):
            q = p if op == 'tst' else p[1:]
            rhs = shop(q[1], q[2] if len(q) > 2 else None)
            bits = reg(q[0])[2]; t, st = ('uint64_t', 'int64_t') if bits == 64 else ('uint32_t', 'int32_t')
            out.append('  { %s r = (%s)(%s) & (%s)(%s); fn = (%s)r < 0; fz = r == 0; fc = 0; fv = 0;%s }' % (t, t, rd(q[0]), t, rhs, st,
                       (' x[%d] = (uint64_t)r;' % reg(p[0])[1]) if op == 'ands' else ''))
            if op == 'ands': track.pop(reg(p[0])[1], None)
            continue
        if op == 'fcmp':
            a2 = fval(p[0]); b2 = '0.0' if p[1].startswith('#') else fval(p[1])
            out.append('  { double a = %s, b = %s; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }' % (a2, b2)); continue
        if op in ('ucvtf', 'scvtf') and not p[1].startswith('v'):
            k, n, b = reg(p[1]); src = rd(p[1])
            src = ('(int64_t)%s' if b == 64 else '(int32_t)%s') % src if op == 'scvtf' else src
            fb = int(p[2][1:], 0) if len(p) == 3 else 0  # fixed-point fbits
            fset(p[0], '(%s)(%s)%s' % ('float' if reg(p[0])[2] == 32 else 'double', src, ' / %d.0' % (1 << fb) if fb else '')); continue
        if op == 'fnmul' and len(p) == 3 and '.' not in p[0]:
            fset(p[0], '(-(%s * %s))' % (fval(p[1]), fval(p[2]))); continue
        if op == 'mneg' and not p[0].startswith('v'):
            wr(p[0], '(0 - %s * %s)' % (rd(p[1]), rd(p[2]))); continue
        if op in ('rev', 'rev32') and len(p) == 2 and re.match(r'[wx]\d+$', p[0]) and (op == 'rev' or p[0].startswith('x')):
            if p[0].startswith('w'): wr(p[0], '(uint64_t)__builtin_bswap32((uint32_t)%s)' % rd(p[1]))
            elif op == 'rev': wr(p[0], '__builtin_bswap64((uint64_t)%s)' % rd(p[1]))
            else: wr(p[0], '({ uint64_t v_ = (uint64_t)%s; ((uint64_t)__builtin_bswap32((uint32_t)(v_ >> 32)) << 32) | __builtin_bswap32((uint32_t)v_); })' % rd(p[1]))
            continue
        if op in ('fmul', 'fdiv', 'fadd', 'fsub') and len(p) == 3 and '.' not in p[0]:
            c = {'fmul': '*', 'fdiv': '/', 'fadd': '+', 'fsub': '-'}[op]
            fset(p[0], '(%s %s %s)' % (fval(p[1]), c, fval(p[2]))); continue
        if op == 'fabd' and len(p) == 3 and '.' not in p[0]:  # scalar absolute difference |a - b|
            fset(p[0], '__builtin_fabs(%s - %s)' % (fval(p[1]), fval(p[2]))); continue
        if op in ('fcvtzs', 'fcvtzu', 'fcvtpu', 'fcvtps', 'fcvtmu', 'fcvtms') and len(p) in (2, 3) and '.' not in p[0]:
            f = fval(p[1]) if len(p) == 2 else '(%s * %d.0)' % (fval(p[1]), 1 << int(p[2][1:], 0)); rnd = {'z': 'trunc', 'p': 'ceil', 'm': 'floor'}[op[4]]
            t = ('uint64_t' if reg(p[0])[2] == 64 else 'uint32_t') if op.endswith('u') else ('int64_t' if reg(p[0])[2] == 64 else 'int32_t')
            wr(p[0], '(uint64_t)(%s)__builtin_%s(%s)' % (t, rnd, f)); continue
        if op == 'bfi':
            lsb, w = int(p[2][1:], 0), int(p[3][1:], 0); mask = ((1 << w) - 1) << lsb
            wr(p[0], '(%s & ~0x%xULL) | ((%s << %d) & 0x%xULL)' % (rd(p[0]), mask, rd(p[1]), lsb, mask)); continue
        if op == 'bfxil':
            lsb, w = int(p[2][1:], 0), int(p[3][1:], 0); mask = (1 << w) - 1
            wr(p[0], '(%s & ~0x%xULL) | ((%s >> %d) & 0x%xULL)' % (rd(p[0]), mask, rd(p[1]), lsb, mask)); continue
        if op in ('ubfiz', 'sbfiz'):
            lsb, w = int(p[2][1:], 0), int(p[3][1:], 0)
            if op == 'ubfiz': wr(p[0], '(%s & 0x%xULL) << %d' % (rd(p[1]), (1 << w) - 1, lsb))
            else: wr(p[0], '(uint64_t)(((int64_t)((uint64_t)%s << %d)) >> %d) << %d' % (rd(p[1]), 64 - w, 64 - w, lsb))  # widen first: w-register reads are uint32_t
            continue
        if op in ('ubfx', 'sbfx'):
            lsb, w = int(p[2][1:], 0), int(p[3][1:], 0)
            if op == 'ubfx': wr(p[0], '(%s >> %d) & 0x%xULL' % (rd(p[1]), lsb, (1 << w) - 1))
            else: wr(p[0], '(uint64_t)(((int64_t)((uint64_t)%s << %d)) >> %d)' % (rd(p[1]), 64 - lsb - w, 64 - w))
            continue
        if op == 'cnt' and p[0].endswith('.8b'):
            n, m2 = int(p[0][1:].split('.')[0]), int(p[1][1:].split('.')[0])
            out.append('  v[%d] = (u128)lift_cnt8((uint64_t)v[%d]);' % (n, m2)); continue
        if op == 'uaddlv' and p[1].endswith('.8b'):
            out.append('  v[%d] = (u128)lift_sum8((uint64_t)v[%d]);' % (reg(p[0])[1], int(p[1][1:].split('.')[0]))); continue
        if op in ('udiv', 'sdiv'):
            k, n, bb = reg(p[0])
            if op == 'udiv': e = '(%s) ? (%s / %s) : 0' % (rd(p[2]), rd(p[1]), rd(p[2]))
            else:
                t = 'int64_t' if bb == 64 else 'int32_t'
                e = '(%s) ? (uint64_t)((%s)%s / (%s)%s) : 0' % (rd(p[2]), t, rd(p[1]), t, rd(p[2]))
            wr(p[0], e); continue
        if op in ('msub', 'madd'):
            wr(p[0], '%s %s %s * %s' % (rd(p[3]), '-' if op == 'msub' else '+', rd(p[1]), rd(p[2]))); continue
        if op == 'mul' and not p[0].startswith('v'):
            wr(p[0], '%s * %s' % (rd(p[1]), rd(p[2]))); continue
        if op in ('lsl', 'lsr', 'asr') and p[2].startswith('#'):
            k, n, bb = reg(p[0]); sh = int(p[2][1:], 0)
            if op == 'asr': e = '(uint64_t)((%s)%s >> %d)' % ('int64_t' if bb == 64 else 'int32_t', rd(p[1]), sh)
            else: e = '%s %s %d' % (rd(p[1]), '<<' if op == 'lsl' else '>>', sh)
            wr(p[0], e); continue
        if op in ('csel', 'csinc', 'csinv', 'csneg'):
            c = cond_c('b.' + p[3]); f = rd(p[2])
            f = {'csel': f, 'csinc': '%s + 1' % f, 'csinv': '~%s' % f, 'csneg': '-%s' % f}[op]
            wr(p[0], '(%s) ? (uint64_t)%s : (uint64_t)(%s)' % (c, rd(p[1]), f)); continue
        if op in ('clz', 'rbit') and len(p) == 2:
            bb = reg(p[0])[2]
            if op == 'clz': wr(p[0], '(%s) ? (uint64_t)__builtin_clz%s(%s) : %dULL' % (rd(p[1]), 'll' if bb == 64 else '', rd(p[1]), bb))
            else: raise Unsupported('rbit')
            continue
        if op in ('neg', 'mvn') and len(p) == 3:
            m = re.match(r'(lsl|lsr|asr) #(\d+)$', p[2].strip())
            if not m: raise Unsupported('%s %s' % (op, args))
            w = reg(p[1])[2]; sh = int(m.group(2)); r1 = rd(p[1])
            e = {'lsl': '(%s << %d)', 'lsr': '(%s >> %d)', 'asr': '(uint64_t)((int%d_t)%%s >> %%d)' % w}[m.group(1)] % (r1, sh)
            wr(p[0], ('-%s' if op == 'neg' else '~%s') % e); continue
        mvv = re.match(r'v(\d+)\.(8b|16b|4h|8h|2s|4s|2d)$', p[0]) if op in ('neg', 'mvn', 'not') and len(p) == 2 else None
        if mvv:  # vector negate / bitwise not, per lane
            ew, n_ = {'8b': (8, 8), '16b': (8, 16), '4h': (16, 4), '8h': (16, 8), '2s': (32, 2), '4s': (32, 4), '2d': (64, 2)}[mvv.group(2)]
            src = p[1].strip()[1:].split('.')[0]
            if op == 'neg': out.append('  v[%s] = lift_vi(1, 0, v[%s], %d, %d);' % (mvv.group(1), src, ew, n_))
            else: out.append('  v[%s] = ~v[%s]%s;' % (mvv.group(1), src, ' & (u128)0xffffffffffffffffULL' if ew * n_ == 64 else ''))
            continue
        if op in ('neg', 'mvn') and len(p) == 2:
            wr(p[0], ('-%s' if op == 'neg' else '~%s') % rd(p[1])); continue
        if op in ('bic', 'orn') and len(p) == 3 and not p[1].startswith('#'):
            wr(p[0], '%s %s ~%s' % (rd(p[1]), '&' if op == 'bic' else '|', rd(p[2]))); continue
        if op in ('lsl', 'lsr', 'asr', 'lslv', 'lsrv', 'asrv') and len(p) == 3 and not p[2].startswith('#'):
            k, n, bb = reg(p[0]); sh = '(%s & %d)' % (rd(p[2]), bb - 1); o = op[:3]
            if o == 'asr': e = '(uint64_t)((%s)%s >> %s)' % ('int64_t' if bb == 64 else 'int32_t', rd(p[1]), sh)
            else: e = '%s %s %s' % (rd(p[1]), '<<' if o == 'lsl' else '>>', sh)
            wr(p[0], e); continue
        if op in ('ccmp', 'ccmn') and len(p) == 4:  # flags = cond ? compare(Rn, op2) : #nzcv
            nzcv = int(p[2].lstrip('#'), 0); c_ = cond_c('b.' + p[3])
            rhs = '0x%xULL' % int(p[1][1:], 0) if p[1].startswith('#') else rd(p[1])
            out.append('  if (%s) {' % c_)
            (set_sub_flags if op == 'ccmp' else set_add_flags)(rd(p[0]), rhs, reg(p[0])[2])
            out.append('  } else { fn = %d; fz = %d; fc = %d; fv = %d; }' % ((nzcv >> 3) & 1, (nzcv >> 2) & 1, (nzcv >> 1) & 1, nzcv & 1))
            continue
        if op == 'fccmp':
            c = cond_c('b.' + p[3]); nz = int(p[2][1:], 0)
            a2 = fval(p[0]); b2 = '0.0' if p[1].startswith('#') else fval(p[1])
            out.append('  if (%s) { double a = %s, b = %s; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = %d; fz = %d; fc = %d; fv = %d; }'
                       % (c, a2, b2, (nz >> 3) & 1, (nz >> 2) & 1, (nz >> 1) & 1, nz & 1)); continue
        if op == 'extr' and len(p) == 4:  # Rd = (Rn:Rm) >> lsb
            bits = reg(p[0])[2]; lsb = int(p[3][1:], 0)
            if bits == 32: wr(p[0], '(uint32_t)((((uint64_t)(uint32_t)%s << 32) | (uint32_t)%s) >> %d)' % (rd(p[1]), rd(p[2]), lsb))
            else: wr(p[0], '(uint64_t)(((((unsigned __int128)(uint64_t)%s) << 64) | (uint64_t)%s) >> %d)' % (rd(p[1]), rd(p[2]), lsb))
            continue
        if op == 'ror' and len(p) == 3 and not p[0].startswith('v'):  # rotate right (immediate or register)
            bits = reg(p[0])[2]; t = 'uint64_t' if bits == 64 else 'uint32_t'
            amt = '(%d)' % (int(p[2][1:], 0) % bits) if p[2].startswith('#') else '((%s) & %d)' % (rd(p[2]), bits - 1)
            wr(p[0], '({ %s v_ = (%s)%s; unsigned r_ = %s; r_ ? (%s)((v_ >> r_) | (v_ << (%d - r_))) : v_; })' % (t, t, rd(p[1]), amt, t, bits)); continue
        mb = re.match(r'v(\d+)\.(\d+)([hs])$', p[0]) if op in ('bic', 'orr') and len(p) >= 2 and p[1].startswith('#') else None
        if mb:  # vector bitwise with a per-lane immediate (optionally shifted)
            n_, lanes, ew = mb.group(1), int(mb.group(2)), 16 if mb.group(3) == 'h' else 32
            imm_ = int(p[1][1:], 0) << (int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0)
            mask = 0
            for i_ in range(lanes): mask |= (imm_ & ((1 << ew) - 1)) << (ew * i_)
            out.append('  v[%s] = (v[%s] %s ((((u128)0x%xULL) << 64) | (u128)0x%xULL))%s;' % (n_, n_, '& ~' if op == 'bic' else '|', mask >> 64, mask & 0xffffffffffffffff,
                       ' & (u128)0xffffffffffffffffULL' if lanes * ew == 64 else '')); continue  # a 64-bit form clears the upper half
        if op in ('smaddl', 'umaddl', 'smsubl', 'umsubl'):
            sg = op[0] == 's'; t = 'int32_t' if sg else 'uint32_t'; t64 = 'int64_t' if sg else 'uint64_t'
            wr(p[0], '%s %s (uint64_t)((%s)(%s)%s * (%s)(%s)%s)' % (rd(p[3]), '+' if 'add' in op else '-', t64, t, rd(p[1]), t64, t, rd(p[2]))); continue
        if op in ('umulh', 'smulh'):  # high 64 bits of the 128-bit product
            if op == 'umulh': wr(p[0], '(uint64_t)(((unsigned __int128)(uint64_t)%s * (uint64_t)%s) >> 64)' % (rd(p[1]), rd(p[2])))
            else: wr(p[0], '(uint64_t)(((__int128)(int64_t)%s * (int64_t)%s) >> 64)' % (rd(p[1]), rd(p[2])))
            continue
        if op in ('smull', 'umull') and not p[0].startswith('v'):
            t = 'int32_t' if op == 'smull' else 'uint32_t'
            wr(p[0], '(uint64_t)((%s)(%s)%s * (%s)(%s)%s)' % ('int64_t' if op == 'smull' else 'uint64_t', t, rd(p[1]), 'int64_t' if op == 'smull' else 'uint64_t', t, rd(p[2]))); continue
        if op == 'fcsel':
            fset(p[0], '(%s) ? %s : %s' % (cond_c('b.' + p[3]), fval(p[1]), fval(p[2]))); continue
        if op in ('fneg', 'fabs', 'fsqrt') and len(p) == 2 and '.' not in p[0]:
            f = {'fneg': '-(%s)', 'fabs': '__builtin_fabs(%s)', 'fsqrt': '__builtin_sqrt(%s)'}[op] % fval(p[1])
            fset(p[0], f); continue
        if op in ('fmin', 'fmax', 'fminnm', 'fmaxnm') and len(p) == 3 and '.' not in p[0]:
            f = '__builtin_fmin' if 'min' in op else '__builtin_fmax'
            if op in ('fmin', 'fmax'):  # fmin/fmax return NaN when either operand is NaN (fminnm/fmaxnm return the number)
                fset(p[0], '({ __typeof__(%s) a_ = %s, b_ = %s; (a_ != a_ || b_ != b_) ? a_ + b_ : %s(a_, b_); })' % (fval(p[1]), fval(p[1]), fval(p[2]), f)); continue
            fset(p[0], '%s(%s, %s)' % (f, fval(p[1]), fval(p[2]))); continue
        if op == 'fcvt':
            fset(p[0], '(%s)%s' % ('float' if reg(p[0])[2] == 32 else 'double', fval(p[1]))); continue
        if op in ('fmadd', 'fmsub', 'fnmadd', 'fnmsub'):
            e = {'fmadd': '%s * %s + %s', 'fmsub': '-(%s * %s) + %s', 'fnmadd': '-(%s * %s) - %s', 'fnmsub': '%s * %s - %s'}[op] % (fval(p[1]), fval(p[2]), fval(p[3]))
            fset(p[0], e); continue
        if op == 'sxtw': wr(p[0], '(uint64_t)(int64_t)(int32_t)%s' % rd(p[1])); continue
        if op in ('sxth', 'sxtb', 'uxth', 'uxtb'):
            t = {'sxth': 'int16_t', 'sxtb': 'int8_t', 'uxth': 'uint16_t', 'uxtb': 'uint8_t'}[op]
            wr(p[0], '(uint64_t)(int64_t)(%s)%s' % (t, rd(p[1]))); continue
        if op in ('cinc', 'cinv', 'cneg'):
            c = cond_c('b.' + p[2]); f = {'cinc': '%s + 1', 'cinv': '~%s', 'cneg': '-%s'}[op] % rd(p[1])
            wr(p[0], '(%s) ? (uint64_t)(%s) : (uint64_t)%s' % (c, f, rd(p[1]))); continue
        if op == 'csetm':
            wr(p[0], '(%s) ? ~0ULL : 0ULL' % cond_c('b.' + p[1])); continue
        if op == 'movi' and re.match(r'd\d+$', p[0]):
            k, n, b = reg(p[0]); out.append('  v[%d] = (u128)0x%xULL;' % (n, int(p[1][1:], 0))); continue
        md = re.match(r'v(\d+)\.(8b|16b|4h|8h)$', p[0]) if op == 'dup' and len(p) == 2 and re.match(r'[wx]\d+$', p[1].strip()) else None
        if md:  # dup from a general register, byte/halfword lanes
            ew = 8 if md.group(2) in ('8b', '16b') else 16; tot = 64 if md.group(2) in ('8b', '4h') else 128
            rep = sum(1 << (ew * i) for i in range(64 // ew))
            out.append('  { uint64_t q = (uint64_t)(%s & 0x%xULL) * 0x%xULL; v[%s] = %s; }' % (rd(p[1]), (1 << ew) - 1, rep, md.group(1), '((u128)q << 64) | q' if tot == 128 else '(u128)q'))
            continue
        mz = re.match(r'v(\d+)\.(8b|16b|4h|8h|2s|4s|2d)$', p[0]) if op in ('cmeq', 'cmhs', 'cmge', 'cmgt') and len(p) == 3 and p[2].strip() in ('#0', '#0x0') else None
        if mz:  # compare each lane with zero
            ew, n = {'8b': (8, 8), '16b': (8, 16), '4h': (16, 4), '8h': (16, 8), '2s': (32, 2), '4s': (32, 4), '2d': (64, 2)}[mz.group(2)]
            out.append('  v[%s] = lift_vi(%d, v[%s], 0, %d, %d);' % (mz.group(1), {'cmeq': 3, 'cmhs': 6, 'cmge': 7, 'cmgt': 5}[op], p[1].strip()[1:].split('.')[0], ew, n)); continue
        ml = re.match(r'v(\d+)\.([bh])\[(\d+)\]$', p[1].strip()) if op in ('umov', 'mov') and len(p) == 2 and re.match(r'[wx]\d+$', p[0].strip()) else None
        if ml:  # byte / halfword lane to a general register
            ew = 8 if ml.group(2) == 'b' else 16
            wr(p[0], '(uint64_t)((v[%s] >> %d) & 0x%xULL)' % (ml.group(1), ew * int(ml.group(3)), (1 << ew) - 1)); continue
        ml = re.match(r'v(\d+)\.([bh])\[(\d+)\]$', p[0].strip()) if op in ('mov', 'ins') and len(p) == 2 and re.match(r'[wx]\d+$', p[1].strip()) else None
        if ml:  # general register into a byte / halfword lane
            ew = 8 if ml.group(2) == 'b' else 16; sh = ew * int(ml.group(3)); n_ = ml.group(1)
            out.append('  v[%s] = (v[%s] & ~((u128)0x%xULL << %d)) | ((u128)(%s & 0x%xULL) << %d);' % (n_, n_, (1 << ew) - 1, sh, rd(p[1]), (1 << ew) - 1, sh)); continue
        me_ = re.match(r'v(\d+)\.([hs])\[(\d)\]$', p[2].strip()) if op in ('mul', 'mla', 'mls') and len(p) == 3 else None
        md_ = re.match(r'v(\d+)\.(4h|8h|2s|4s)$', p[0]) if me_ else None
        if me_ and md_ and re.match(r'v\d+\.(4h|8h|2s|4s)$', p[1].strip()):  # integer multiply by element
            ew = 16 if me_.group(2) == 'h' else 32; n_ = (64 if md_.group(2) in ('4h', '2s') else 128) // ew; mk = (1 << ew) - 1
            an = p[1].strip()[1:].split('.')[0]; dn = md_.group(1)
            acc = {'mul': 'z', 'mla': '(uint64_t)(d_ >> (%d * i)) + z' % ew, 'mls': '(uint64_t)(d_ >> (%d * i)) - z' % ew}[op]
            out.append('  { u128 a_ = v[%s], d_ = v[%s], r_ = 0; uint64_t y = (uint64_t)(v[%s] >> %d) & 0x%xULL; for (int i = 0; i < %d; ++i) { uint64_t z = ((uint64_t)(a_ >> (%d * i)) & 0x%xULL) * y; r_ |= (u128)((%s) & 0x%xULL) << (%d * i); } v[%s] = r_; }  // %s by element'
                       % (an, dn, me_.group(1), ew * int(me_.group(3)), mk, n_, ew, mk, acc, mk, ew, dn, op)); continue
        mi = re.match(r'v(\d+)\.(8b|16b|4h|8h|2s|4s|2d)$', p[0]) if op in ('add', 'sub', 'mul', 'cmeq', 'cmhi', 'cmgt', 'cmhs', 'cmge', 'ushl', 'sshl') and len(p) == 3 and re.match(r'v\d+\.', p[1].strip()) and re.match(r'v\d+\.\w+$', p[2].strip()) else None
        if mi:  # integer lanes
            ew = {'8b': 8, '16b': 8, '4h': 16, '8h': 16, '2s': 32, '4s': 32, '2d': 64}[mi.group(2)]
            n = (64 if mi.group(2) in ('8b', '4h', '2s') else 128) // ew
            o = ['add', 'sub', 'mul', 'cmeq', 'cmhi', 'cmgt', 'cmhs', 'cmge', 'ushl', 'sshl'].index(op)
            out.append('  v[%s] = lift_vi(%d, v[%s], v[%s], %d, %d);' % (mi.group(1), o, p[1].strip()[1:].split('.')[0], p[2].strip()[1:].split('.')[0], ew, n)); continue
        if op in ('addv', 'uaddlv') and re.match(r'[bhs]\d+$', p[0]) and re.match(r'v\d+\.(8b|16b|4h|8h|4s)$', p[1].strip()):
            sfx = p[1].strip().split('.')[1]; ew = {'8b': 8, '16b': 8, '4h': 16, '8h': 16, '4s': 32}[sfx]; n = (64 if sfx in ('8b', '4h') else 128) // ew
            rb = {'b': 8, 'h': 16, 's': 32}[p[0][0]] if op == 'addv' else 2 * ew
            out.append('  { uint64_t t = 0; for (int i = 0; i < %d; ++i) t += (uint64_t)((v[%s] >> (%d * i)) & 0x%xULL); v[%d] = (u128)(t & 0x%xULL); }' % (n, p[1].strip()[1:].split('.')[0], ew, (1 << ew) - 1, int(p[0][1:]), (1 << rb) - 1)); continue
        if op in ('ushll2', 'sshll2', 'ushll', 'sshll', 'uxtl', 'sxtl', 'uxtl2', 'sxtl2') and re.match(r'v\d+\.(8h|4s|2d)$', p[0]):
            dw = {'8h': 16, '4s': 32, '2d': 64}[p[0].split('.')[1]]; ew = dw // 2; hi = op.endswith('2'); sg = op[0] == 's'
            sh = int(p[2][1:], 0) if len(p) > 2 else 0
            d, sn = p[0][1:].split('.')[0], p[1].strip()[1:].split('.')[0]
            ext = '(uint64_t)(int64_t)(int%d_t)' % ew if sg else '(uint64_t)'
            out.append('  { u128 r = 0; for (int i = 0; i < %d; ++i) { uint%d_t e = (uint%d_t)(v[%s] >> (%d * (i + %d))); r |= ((u128)((%se << %d) & 0x%xULL)) << (%d * i); } v[%s] = r; }' % (128 // dw, ew, ew, sn, ew, (128 // dw) if hi else 0, ext, sh, (1 << dw) - 1 if dw < 64 else 0xffffffffffffffff, dw, d)); continue
        if op == 'ext' and len(p) == 4 and re.match(r'v\d+\.(16b|8b)$', p[0]):
            d, n_, m_ = [q.strip()[1:].split('.')[0] for q in p[:3]]; k = int(p[3][1:], 0); w = 16 if '.16b' in p[0] else 8
            if w == 16: e = '(v[%s] >> %d)' % (n_, 8 * k) + (' | (v[%s] << %d)' % (m_, 8 * (16 - k)) if k else '')
            else: e = '(u128)((((uint64_t)v[%s]) >> %d)' % (n_, 8 * k) + (' | (((uint64_t)v[%s]) << %d)' % (m_, 8 * (8 - k)) if k else '') + ')'
            out.append('  { u128 t = %s; v[%s] = t; }' % (e, d)); continue
        if op in ('xtn', 'xtn2') and len(p) == 2 and re.match(r'v\d+\.(8b|16b|4h|8h|2s|4s)$', p[0]):
            ew = {'8b': 8, '16b': 8, '4h': 16, '8h': 16, '2s': 32, '4s': 32}[p[0].split('.')[1]]; n = 64 // ew
            d, sn = p[0][1:].split('.')[0], p[1].strip()[1:].split('.')[0]
            shift = 64 if op == 'xtn2' else 0
            keep = '(v[%s] & (u128)0xffffffffffffffffULL)' % d if op == 'xtn2' else '(u128)0'
            out.append('  { u128 r = %s; for (int i = 0; i < %d; ++i) r |= (u128)((uint64_t)(v[%s] >> (%d * i)) & 0x%xULL) << (%d + %d * i); v[%s] = r; }' % (keep, n, sn, 2 * ew, (1 << ew) - 1, shift, ew, d)); continue
        vm2 = re.match(r'v(\d+)\.(2s|4s)$', p[0]) if p else None
        if vm2 and op in ('fmul', 'fadd', 'fsub', 'fdiv') and len(p) == 3 and re.match(r'v\d+\.s\[\d\]$', p[2]):  # by-element float op
            lanes = 2 if vm2.group(2) == '2s' else 4; en, el = re.match(r'v(\d+)\.s\[(\d)\]$', p[2]).groups()
            o = {'fdiv': 0, 'fmul': 1, 'fadd': 2, 'fsub': 3}[op]
            out.append('  v[%s] = lift_vf(%d, v[%s], lift_vsplat((uint32_t)(v[%s] >> (32 * %s)), %d), %d);' % (vm2.group(1), o, p[1][1:].split('.')[0], en, el, lanes, lanes)); continue
        if op == 'fmov' and re.match(r'v\d+\.2d$', p[0]) and p[1].startswith('#'):  # both double lanes
            bits = struct.unpack('<Q', struct.pack('<d', float(p[1][1:])))[0]
            out.append('  v[%s] = ((u128)0x%xULL << 64) | 0x%xULL;' % (p[0][1:].split('.')[0], bits, bits)); continue
        if vm2 and op == 'fmov' and p[1].startswith('#'):
            bits = struct.unpack('<I', struct.pack('<f', float(p[1][1:])))[0]
            out.append('  v[%s] = lift_vsplat(0x%xULL, %d);' % (vm2.group(1), bits, 2 if vm2.group(2) == '2s' else 4)); continue
        if vm2 and op == 'movi' and p[1].startswith('#'):
            imm = int(p[1][1:], 0) << (int(re.search(r'lsl #(\d+)', args).group(1)) if 'lsl' in args else 0)
            out.append('  v[%s] = lift_vsplat(0x%xULL, %d);' % (vm2.group(1), imm & 0xffffffff, 2 if vm2.group(2) == '2s' else 4)); continue
        AR_ = {'8b': (8, 8), '16b': (8, 16), '4h': (16, 4), '8h': (16, 8), '2s': (32, 2), '4s': (32, 4), '1d': (64, 1), '2d': (64, 2)}
        def vreg_(t):
            mm = re.match(r'v(\d+)\.(\w+)$', t.strip()); return (int(mm.group(1)), mm.group(2)) if mm and mm.group(2) in AR_ else None
        WOPS_ = {'saddl': ('s', '+', 0), 'uaddl': ('u', '+', 0), 'ssubl': ('s', '-', 0), 'usubl': ('u', '-', 0),
                 'smull': ('s', '*', 0), 'umull': ('u', '*', 0), 'smlal': ('s', '*', 1), 'umlal': ('u', '*', 1),
                 'smlsl': ('s', '*', -1), 'umlsl': ('u', '*', -1)}
        bop_ = op[:-1] if op.endswith('2') and op[:-1] in WOPS_ else op
        if bop_ in WOPS_ and len(p) == 3 and all(vreg_(t) for t in p):
            # widening: wide lane i = narrow lane i (+ half for the "2" forms) of each source
            sg_, c_, acc_ = WOPS_[bop_]; (dn, dt), (an, at), (bn, bt) = vreg_(p[0]), vreg_(p[1]), vreg_(p[2])
            ew, n_ = AR_[dt]; nw = ew // 2; base_ = (AR_[at][1] - n_) if op.endswith('2') else 0
            ext_ = (lambda e: '(int64_t)(int%d_t)(%s)' % (nw, e)) if sg_ == 's' else (lambda e: '(uint64_t)(%s)' % e)
            nm_ = (1 << nw) - 1; wm_ = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1
            x_ = ext_('(uint%d_t)(v[%d] >> (%d * (i + %d)))' % (nw, an, nw, base_)); y_ = ext_('(uint%d_t)(v[%d] >> (%d * (i + %d)))' % (nw, bn, nw, base_))
            body_ = '(uint64_t)(%s %s %s)' % (x_, c_, y_)
            if acc_: body_ = '((uint64_t)(v[%d] >> (%d * i)) %s %s)' % (dn, ew, '+' if acc_ > 0 else '-', body_)
            out.append('  { u128 r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t z = %s; r_ |= (u128)(z & 0x%xULL) << (%d * i); } v[%d] = r_; }' % (n_, body_, wm_, ew, dn))
            continue
        if op in ('shrn', 'shrn2', 'rshrn', 'rshrn2') and len(p) == 3 and vreg_(p[0]) and vreg_(p[1]) and p[2].startswith('#'):
            (dn, dt), (an, at) = vreg_(p[0]), vreg_(p[1]); sh = int(p[2][1:], 0); ew, n_ = AR_[at]; nw = ew // 2
            hi_ = op.endswith('2'); rnd = (1 << (sh - 1)) if op.startswith('r') else 0
            out.append('  { u128 r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t e = (uint64_t)(v[%d] >> (%d * i)) & 0x%xULL; r_ |= (u128)(((e + %dULL) >> %d) & 0x%xULL) << (%d * i); } v[%d] = %s; }'
                       % (n_, an, ew, 0xffffffffffffffff if ew == 64 else (1 << ew) - 1, rnd, sh, (1 << nw) - 1, nw, dn,
                          '(v[%d] & (u128)0xffffffffffffffffULL) | (r_ << 64)' % dn if hi_ else 'r_'))
            continue
        bw_ = op[:-1] if op.endswith('2') and op[:-1] in ('saddw', 'uaddw', 'ssubw', 'usubw') else op
        if bw_ in ('saddw', 'uaddw', 'ssubw', 'usubw') and len(p) == 3 and all(vreg_(t) for t in p):
            # wide lane i = wide lane i of the first source +/- narrow lane i (+ half for "2") of the second
            (dn, dt), (an, _), (bn, bt) = vreg_(p[0]), vreg_(p[1]), vreg_(p[2]); ew, n_ = AR_[dt]; nw = ew // 2
            hi_ = (64 // nw) if op.endswith('2') else 0; sg_ = bw_[0] == 's'; c_ = '+' if 'add' in bw_ else '-'
            nm = (1 << nw) - 1; wm = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1
            ext = '(uint64_t)(int64_t)(int%d_t)(uint%d_t)e' % (nw, nw) if sg_ else 'e'
            out.append('  { u128 a_ = v[%d], b_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t e = (uint64_t)(b_ >> (%d * (i + %d))) & 0x%xULL; uint64_t w = (uint64_t)(a_ >> (%d * i)) & 0x%xULL; r_ |= (u128)((w %s %s) & 0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (an, bn, n_, nw, hi_, nm, ew, wm, c_, ext, wm, ew, dn, op))
            continue
        if op in ('fcmgt', 'fcmge', 'fcmeq', 'fcmlt', 'fcmle') and len(p) == 3 and vreg_(p[0]) and vreg_(p[1]) and AR_[vreg_(p[0])[1]][0] in (32, 64):
            # float lane compare against a register or #0.0: all-ones lanes where true
            (dn, dt), (an, _) = vreg_(p[0]), vreg_(p[1]); ew, n_ = AR_[dt]; z0 = not vreg_(p[2])
            bn = None if z0 else vreg_(p[2])[0]; ft = 'float' if ew == 32 else 'double'; ut = 'uint32_t' if ew == 32 else 'uint64_t'
            c_ = {'fcmgt': '>', 'fcmge': '>=', 'fcmeq': '==', 'fcmlt': '<', 'fcmle': '<='}[op]
            mk = 0xffffffffffffffff if ew == 64 else 0xffffffff
            out.append('  { u128 a_ = v[%d], b_ = %s, r_ = 0; for (int i = 0; i < %d; ++i) { %s xa = (%s)(a_ >> (%d * i)), xb = (%s)(b_ >> (%d * i)); %s fa, fb; memcpy(&fa, &xa, sizeof fa); memcpy(&fb, &xb, sizeof fb); if (fa %s fb) r_ |= (u128)0x%xULL << (%d * i); } v[%d] = r_; }  // %s'
                       % (an, '(u128)0' if z0 else 'v[%d]' % bn, n_, ut, ut, ew, ut, ew, ft, c_, mk, ew, dn, op))
            continue
        if op in ('rev64', 'rev32', 'rev16') and len(p) == 2 and vreg_(p[0]) and vreg_(p[1]):
            # reverse element order inside each 64/32/16-bit container
            (dn, dt), (an, _) = vreg_(p[0]), vreg_(p[1]); ew, n_ = AR_[dt]; cw = int(op[3:]); per = cw // ew
            mk = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1
            out.append('  { u128 a_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { int j = (i / %d) * %d + (%d - 1 - i %% %d); r_ |= ((a_ >> (%d * j)) & (u128)0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (an, n_, per, per, per, per, ew, mk, ew, dn, op))
            continue
        if op in ('zip1', 'zip2', 'uzp1', 'uzp2', 'trn1', 'trn2') and len(p) == 3 and all(vreg_(t) for t in p):
            (dn, dt), (an, _), (bn, _) = vreg_(p[0]), vreg_(p[1]), vreg_(p[2]); ew, n_ = AR_[dt]
            mk = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1; part = 1 if op.endswith('2') else 0
            # destination lane i -> (source 0 = first / 1 = second, source lane)
            if op.startswith('zip'): src = ['(%d, %d)' % (i % 2, part * n_ // 2 + i // 2) for i in range(n_)]
            elif op.startswith('uzp'): src = ['(%d, %d)' % (0 if i < n_ // 2 else 1, (2 * i) % n_ + part) for i in range(n_)]
            else: src = ['(%d, %d)' % (i % 2, (i & ~1) + part) for i in range(n_)]
            body = ' '.join('{ u128 s_ = %s ? b_ : a_; r_ |= (((s_ >> (%d * %s)) & (u128)0x%xULL)) << (%d * %d); }'
                            % (t.strip('()').split(',')[0], ew, t.strip('()').split(',')[1].strip(), mk, ew, i) for i, t in enumerate(src))
            out.append('  { u128 a_ = v[%d], b_ = v[%d], r_ = 0; %s v[%d] = r_; }  // %s' % (an, bn, body, dn, op)); continue
        if op in ('shll', 'shll2') and len(p) == 3 and vreg_(p[0]) and vreg_(p[1]):
            (dn, dt), (an, at) = vreg_(p[0]), vreg_(p[1]); ew, n_ = AR_[dt]; nw = ew // 2; hi_ = (64 // nw) if op == 'shll2' else 0
            out.append('  { u128 a_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t e = (uint64_t)(a_ >> (%d * (i + %d))) & 0x%xULL; r_ |= (u128)((e << %d) & 0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (an, n_, nw, hi_, (1 << nw) - 1, nw, 0xffffffffffffffff if ew == 64 else (1 << ew) - 1, ew, dn, op))
            continue
        LOPS_ = {'mla': '((uint64_t)(d_ >> (EW * i)) + x * y)', 'mls': '((uint64_t)(d_ >> (EW * i)) - x * y)',
                 'smin': '(sx < sy ? x : y)', 'smax': '(sx > sy ? x : y)', 'umin': '(x < y ? x : y)', 'umax': '(x > y ? x : y)',
                 'uabd': '(x > y ? x - y : y - x)', 'sabd': '(uint64_t)(sx > sy ? sx - sy : sy - sx)'}
        if op in LOPS_ and len(p) == 3 and all(vreg_(t) for t in p) and not re.search(r'\[', args):
            (dn, dt), (an, _), (bn, _) = vreg_(p[0]), vreg_(p[1]), vreg_(p[2]); ew, n_ = AR_[dt]
            mk = 0xffffffffffffffff if ew == 64 else (1 << ew) - 1
            ex = LOPS_[op].replace('EW', str(ew))
            out.append('  { u128 a_ = v[%d], b_ = v[%d], d_ = v[%d], r_ = 0; for (int i = 0; i < %d; ++i) { uint64_t x = (uint64_t)(a_ >> (%d * i)) & 0x%xULL, y = (uint64_t)(b_ >> (%d * i)) & 0x%xULL; int64_t sx = %s, sy = %s; (void)sx; (void)sy; uint64_t z = %s; r_ |= (u128)(z & 0x%xULL) << (%d * i); } v[%d] = r_; }  // %s'
                       % (an, bn, dn, n_, ew, mk, ew, mk, '(int64_t)x' if ew == 64 else '(int64_t)(int%d_t)x' % ew, '(int64_t)y' if ew == 64 else '(int64_t)(int%d_t)y' % ew, ex, mk, ew, dn, op))
            continue
        if op in ('bsl', 'bit', 'bif') and len(p) == 3 and all(vreg_(t) for t in p):
            (dn, dt), (an, _), (bn, _) = vreg_(p[0]), vreg_(p[1]), vreg_(p[2])
            hm = ' & (u128)0xffffffffffffffffULL' if dt in ('8b', '4h', '2s', '1d') else ''
            if op == 'bsl': e_ = '(v[%d] & v[%d]) | (~v[%d] & v[%d])' % (dn, an, dn, bn)
            elif op == 'bit': e_ = '(v[%d] & v[%d]) | (v[%d] & ~v[%d])' % (an, bn, dn, bn)
            else: e_ = '(v[%d] & ~v[%d]) | (v[%d] & v[%d])' % (an, bn, dn, bn)
            out.append('  v[%d] = (%s)%s;' % (dn, e_, hm)); continue
        if op == 'addp' and len(p) == 2 and re.match(r'd\d+$', p[0]) and re.match(r'v\d+\.2d$', p[1].strip()):
            sn = int(p[1].strip()[1:].split('.')[0])
            out.append('  v[%d] = (u128)((uint64_t)v[%d] + (uint64_t)(v[%d] >> 64));' % (reg(p[0])[1], sn, sn)); continue
        if op in ('frintm', 'frintp', 'frintz', 'frinta', 'frintn', 'frintx', 'frinti') and len(p) == 2 and '.' not in p[0]:
            fn_ = {'frintm': 'floor', 'frintp': 'ceil', 'frintz': 'trunc', 'frinta': 'round', 'frintn': 'rint', 'frintx': 'rint', 'frinti': 'rint'}[op]
            fset(p[0], '__builtin_%s(%s)' % (fn_, fval(p[1]))); continue
        m = op in ('ld2', 'ld3', 'ld4') and re.match(r'\{\s*(v\d+\.(\d+)([bhsd])(?:,\s*v\d+\.\d+[bhsd])*)\s*\},\s*(\[.*)$', args.strip())
        if m:  # de-interleaving multi-register load: element i of register j comes from addr + (i*K + j)*esize
            regs_ = [int(r_.strip().split('.')[0][1:]) for r_ in m.group(1).split(',')]
            lanes, es = int(m.group(2)), {'b': 1, 'h': 2, 's': 4, 'd': 8}[m.group(3)]
            if len(regs_) != int(op[2]): raise Unsupported(op + ' ' + args)
            ad, wb_ = mem(m.group(4))
            out.append('  { uint64_t a_ = (uint64_t)(%s); u128 r_[%d] = {};' % (ad, len(regs_)))
            for i_ in range(lanes):
                for j_ in range(len(regs_)):
                    out.append('    { uint%d_t t = 0; memcpy(&t, (const void *)(a_ + %d), %d); r_[%d] |= (u128)t << %d; }' % (es * 8, (i_ * len(regs_) + j_) * es, es, j_, es * 8 * i_))
            out.append('    ' + ' '.join('v[%d] = r_[%d];' % (r_, j_) for j_, r_ in enumerate(regs_)) + ' }')
            if wb_: wr(wb_[0], wb_[1])
            continue
        m = op == 'ld1r' and re.match(r'\{\s*v(\d+)\.(\d+)([bhsd])\s*\},\s*(\[.*)$', args.strip())
        if m:  # load one element and copy it to every lane
            n_, lanes, es = int(m.group(1)), int(m.group(2)), {'b': 1, 'h': 2, 's': 4, 'd': 8}[m.group(3)]
            ad, wb_ = mem(m.group(4))
            out.append('  { uint%d_t t = 0; memcpy(&t, (const void *)(%s), %d); u128 r_ = 0; for (int i = 0; i < %d; ++i) r_ |= (u128)t << (%d * i); v[%d] = r_; }' % (es * 8, ad, es, lanes, es * 8, n_))
            if wb_: wr(wb_[0], wb_[1])
            continue
        m = op in ('st2', 'st3', 'st4', 'st1') and re.match(r'\{\s*(v\d+\.(\d+)([bhsd])(?:,\s*v\d+\.\d+[bhsd])*)\s*\},\s*(\[.*)$', args.strip())
        if m:  # (interleaving) multi-register store: element i of register j goes to addr + (i*K + j)*esize
            regs_ = [int(r_.strip().split('.')[0][1:]) for r_ in m.group(1).split(',')]
            lanes, es = int(m.group(2)), {'b': 1, 'h': 2, 's': 4, 'd': 8}[m.group(3)]
            kk = int(op[2]); 
            if kk != 1 and len(regs_) != kk: raise Unsupported(op + ' ' + args)
            ad, wb_ = mem(m.group(4))
            for i_ in range(lanes):
                for j_, r_ in enumerate(regs_):
                    off_ = (i_ * len(regs_) + j_) * es if kk != 1 else (j_ * lanes + i_) * es
                    out.append('  { uint%d_t t = (uint%d_t)(v[%d] >> %d); memcpy((void *)((%s) + %d), &t, %d); }' % (es * 8, es * 8, r_, es * 8 * i_, ad, off_, es))
            if wb_: wr(wb_[0], wb_[1])
            continue
        m = op == 'ld1' and re.match(r'\{\s*v(\d+)\.([bhsd])\s*\}\[(\d+)\],\s*\[(\w+)\]$', args.strip())
        if m:  # single-lane load: replace one element, keep the rest
            n_, w = int(m.group(1)), {'b': 8, 'h': 16, 's': 32, 'd': 64}[m.group(2)]; sh = w * int(m.group(3))
            out.append('  { uint%d_t t = 0; memcpy(&t, (const void *)(%s), %d); v[%d] = (v[%d] & ~((((u128)1 << %d) - 1) << %d)) | ((u128)t << %d); }'
                       % (w, rd(m.group(4)), w // 8, n_, n_, w, sh, sh)); continue
        m = op == 'st1' and re.match(r'\{\s*v(\d+)\.([bhsd])\s*\}\[(\d+)\],\s*\[(\w+)\]$', args.strip())
        if m:  # single-lane store
            n_, w = int(m.group(1)), {'b': 8, 'h': 16, 's': 32, 'd': 64}[m.group(2)]; sh = w * int(m.group(3))
            out.append('  { uint%d_t t = (uint%d_t)(v[%d] >> %d); memcpy((void *)(%s), &t, %d); }' % (w, w, n_, sh, rd(m.group(4)), w // 8)); continue
        m = re.match(r'ld1r\s*$', op) and re.match(r'\{\s*v(\d+)\.(2s|4s)\s*\},\s*\[(\w+)\]$', args.strip())
        if m:
            out.append('  { uint32_t t = 0; memcpy(&t, (const void *)(%s), 4); v[%s] = lift_vsplat(t, %d); }' % (rd(m.group(3)), m.group(1), 2 if m.group(2) == '2s' else 4)); continue
        if op in ('sshll', 'ushll') and re.match(r'v\d+\.4s$', p[0]) and re.match(r'v\d+\.4h$', p[1].strip()):
            d, sn, sh = p[0][1:].split('.')[0], p[1].strip()[1:].split('.')[0], int(p[2][1:], 0)
            cast = '(uint32_t)(int32_t)(int16_t)' if op == 'sshll' else '(uint32_t)'
            out.append('  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t h = (uint16_t)(v[%s] >> (16 * i)); r |= (u128)(uint32_t)(%sh << %d) << (32 * i); } v[%s] = r; }' % (sn, cast, sh, d)); continue
        vm = re.match(r'v(\d+)\.(2s|4s)$', p[0]) if p else None
        if vm and op in ('fmin', 'fmax') and len(p) == 3:  # NaN-propagating, unlike lift_vf's fminf/fmaxf
            lanes = 2 if vm.group(2) == '2s' else 4
            out.append('  { u128 r_ = 0; for (int i = 0; i < %d; ++i) { float a_ = lift_lane(v[%s], i), b_ = lift_lane(v[%s], i); r_ = lift_setlane(r_, i, (a_ != a_ || b_ != b_) ? a_ + b_ : __builtin_%sf(a_, b_)); } v[%s] = r_; }'
                       % (lanes, p[1][1:].split('.')[0], p[2][1:].split('.')[0], op, vm.group(1))); continue
        if vm and op in ('fdiv', 'fmul', 'fadd', 'fsub', 'fmin', 'fmax', 'fminnm', 'fmaxnm') and len(p) == 3:
            lanes = 2 if vm.group(2) == '2s' else 4
            o = {'fdiv': 0, 'fmul': 1, 'fadd': 2, 'fsub': 3, 'fmin': 4, 'fminnm': 4, 'fmax': 5, 'fmaxnm': 5}[op]
            out.append('  v[%s] = lift_vf(%d, v[%s], v[%s], %d);' % (vm.group(1), o, p[1][1:].split('.')[0], p[2][1:].split('.')[0], lanes)); continue
        if vm and op in ('scvtf', 'ucvtf', 'fcvtzs', 'fcvtzu', 'fneg', 'fabs') and len(p) == 2:
            lanes = 2 if vm.group(2) == '2s' else 4
            o = {'scvtf': 0, 'ucvtf': 1, 'fcvtzs': 2, 'fcvtzu': 3, 'fneg': 4, 'fabs': 5}[op]
            out.append('  v[%s] = lift_vf1(%d, v[%s], %d);' % (vm.group(1), o, p[1][1:].split('.')[0], lanes)); continue
        if vm and op == 'dup':
            lanes = 2 if vm.group(2) == '2s' else 4
            src = rd(p[1]) if re.match(r'[wx]\d+$', p[1]) else '(uint32_t)(v[%s] >> (32 * %s))' % tuple(re.match(r'v(\d+)\.s\[(\d)\]', p[1]).groups())
            out.append('  { uint64_t e = (uint32_t)(%s); v[%s] = lift_vsplat(e, %d); }' % (src, vm.group(1), lanes)); continue
        m = re.match(r'v(\d+)\.s\[(\d)\]$', p[0]) if p and op in ('mov', 'ins') else None
        if m:
            n, lane = int(m.group(1)), int(m.group(2))
            mm = re.match(r'v(\d+)\.s\[(\d)\]$', p[1])
            src = '(uint32_t)(v[%s] >> (32 * %s))' % mm.groups() if mm else '(uint32_t)%s' % rd(p[1])
            out.append('  v[%d] = (v[%d] & ~((u128)0xffffffffULL << %d)) | ((u128)%s << %d);' % (n, n, 32 * lane, src, 32 * lane)); continue
        if op == 'mov' and len(p) == 2 and re.match(r'[wx]\d+$', p[0]) and re.match(r'v(\d+)\.s\[(\d)\]$', p[1]):
            wr(p[0], '(uint32_t)(v[%s] >> (32 * %s))' % re.match(r'v(\d+)\.s\[(\d)\]$', p[1]).groups()); continue
        if op == 'cset':
            wr(p[0], '(%s) ? 1ULL : 0ULL' % cond_c('b.' + p[1])); continue
        if op in ('ldrsw', 'ldrsh', 'ldrsb', 'ldursw', 'ldursh', 'ldursb'):
            b = {'w': 32, 'h': 16, 'b': 8}[op[-1]]
            ad, wb = mem(','.join(p[1:]))
            out.append('  { int%d_t t = 0; memcpy(&t, (const void *)(%s), %d); x[%d] = %s; }' % (b, ad, b // 8, reg(p[0])[1],
                       '(uint64_t)(int64_t)t' if p[0][0] == 'x' else '(uint32_t)(int32_t)t'))
            track.pop(reg(p[0])[1], None)
            if wb: wr(wb[0], wb[1])
            continue
        if op.startswith('b.'):
            t = int(re.search(r'0x([0-9a-f]+)', args).group(1), 16)
            flush(); out.append('  if (%s) goto L_%x;' % (cond_c(op), t)); continue
        if op in ('cbz', 'cbnz'):
            t = int(re.search(r'0x([0-9a-f]+)', p[1]).group(1), 16)
            flush(); out.append('  if (%s %s 0) goto L_%x;' % (rd(p[0]), '==' if op == 'cbz' else '!=', t)); continue
        a_ = a
        if op == 'blr':
            flush(); emit_call(rd(p[0]), 4, returns_float(a), 'indirect'); continue
        if op == 'br' and a in jtabs:
            flush(); n, tl = jtabs[a]
            out.append('  switch (x[%d]) { %s default: abort(); }  // jump table' % (n, ' '.join('case 0x%xULL: goto L_%x;' % (t, t) for t in sorted(set(tl)))))
            continue
        def _after_epilogue(a):
            # br is a tail call if an `ldp x29, x30` epilogue precedes it with no branch/call in between
            for _, o2, g2 in reversed(ins[max(0, pos[a] - 16):pos[a]]):
                if o2 in ('bl', 'blr', 'ret', 'b', 'br', 'cbz', 'cbnz', 'tbz', 'tbnz') or o2.startswith('b.'): return False
                if o2 == 'ldp' and g2.replace(' ', '').startswith('x29,x30'): return True
            return False
        def _frameless(a):
            # a leaf that never saved x30 or moved sp: its br is a tail call too (Field::SceSetGraphic: ldr x1; br x1)
            for _, o2, g2 in ins[:pos[a]]:
                g = g2.replace(' ', '')
                if (o2 in ('stp', 'str') and 'x30' in g) or (o2 in ('sub', 'add', 'stp', 'str') and (g.startswith('sp,') or ',[sp,#-' in g and g.endswith('!'))):
                    return False
            return True
        if op == 'br' and not _after_epilogue(a) and not _frameless(a):
            raise Unsupported('br %s at %x is neither a recognised jump table nor a tail call' % (args, a))
        if op == 'br' and not p[0].startswith('x16') and not p[0].startswith('x17'):
            # indirect tail call (after the epilogue): call through the register, then return its result
            flush(); emit_call(rd(p[0]), 4, returns_float(a), 'indirect'); out.append('  return RET;'); continue
        tail = False
        if op == 'b':
            t = int(re.search(r'0x([0-9a-f]+)', args).group(1), 16)
            if inside(t):
                flush(); out.append('  goto L_%x;' % t); continue
            tail = True
        if op in ('bl', 'b'):
            m = re.search(r'<([^>@]+)', args)
            if not m: raise Unsupported('call without target at %x' % a)
            name = m.group(1)
            if '+' in name:  # unnamed local function: call it by address
                t = int(re.search(r'0x([0-9a-f]+)', args).group(1), 16)
                flush()
                if callees is not None: callees.add(t)
                emit_call('0x%xUL' % t, 'dddddddd', fret_kind(a), 'FUN_%x' % t)  # no signature: pass d0-d7 whole, as for FUN_ names
                if tail: out.append('  return RET;')
                continue
            flush()
            if name == '_ZdlPv': out.append('  lift_delete((void *)x[0]);')
            elif name == '_Znwm': out.append('  x[0] = (uint64_t)lift_new(x[0]);')
            elif name in ('_ZnwmRKSt9nothrow_t', '_Znam', '_ZnamRKSt9nothrow_t'): out.append('  x[0] = (uint64_t)lift_new(x[0]);')
            elif name in ('_ZdaPv', '_ZdlPvRKSt9nothrow_t', '_ZdaPvRKSt9nothrow_t'): out.append('  lift_delete((void *)x[0]);')
            elif name == 'free': out.append('  free((void *)x[0]);')
            # std::thread plumbing in a thread entry that the host runs synchronously (Debugs::saveBinaryThreadFunc):
            # no thread-local slot to set, and the thread_struct pointer it receives is null
            elif name == '_ZNSt6__ndk119__thread_local_dataEv': out.append('  { static uint32_t key_; x[0] = (uint64_t)&key_; }')
            elif name == 'pthread_setspecific': out.append('  x[0] = 0;')
            elif name == '_ZNSt6__ndk115__thread_structD1Ev': pass
            elif name in ('__stack_chk_fail', '_Unwind_Resume', 'abort'): out.append('  abort();')
            elif name == '_ZNSt6__ndk112__next_primeEm':
                out.append('  { uint64_t n = x[0]; if (n < 2) n = 2; for (;; ++n) { bool pr = true; for (uint64_t d = 2; d * d <= n; ++d) if (n % d == 0) { pr = false; break; } if (pr) break; } x[0] = n; }  // std::__next_prime')
            elif name == 'sincosf':
                out.append('  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf')
            elif name in FLIBC:
                n_, f_ = FLIBC[name]
                out.append('  v[0] = lift_fbits(%s(%s));  // libm' % (f_, ', '.join('lift_f32(v[%d])' % k for k in range(n_))))
            elif name in DLIBC:
                n_, f_ = DLIBC[name]
                out.append('  v[0] = lift_dbits(%s(%s));  // libm' % (f_, ', '.join('lift_f64(v[%d])' % k for k in range(n_))))
            elif name in LIBC:
                out.append('  x[0] = (uint64_t)(%s);  // libc' % LIBC[name])
            elif name == '__cxa_guard_acquire':
                out.append('  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)')
            elif name == '__cxa_guard_release':
                out.append('  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release')
            elif name == '__cxa_guard_abort':
                out.append('  (void)0;  // __cxa_guard_abort')
            elif name in ('_ZNSt6__ndk16localeC1Ev', '_ZNSt6__ndk16localeD1Ev', '_ZNSt6__ndk18ios_baseD2Ev'):
                out.append('  (void)0;  // %s: no state on the host' % name)
            elif name == '_ZNSt6__ndk18ios_base4initEPv':
                out.append('  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)')
                out.append('  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)')
            elif name == '_ZNSt6__ndk113basic_ostreamIcNS_11char_traitsIcEEElsEi':
                out.append('  lift_ostringstream_put_int(x[0], (int)x[1]);  // ostream << int (returns the stream in x0)')
            elif name == '_ZNKSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strEv':
                out.append('  lift_ostringstream_str(x[0] - 8, (void *)x[8]);  // stringbuf::str(): result string at x8')
            elif name in ('_ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv', '_ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_out_of_rangeEv'):
                out.append('  abort();  // %s' % name)
            elif name == '__cxa_atexit': out.append('  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit')
            elif name in ('__vsprintf_chk', '__vsnprintf_chk', 'vsprintf', 'vsnprintf'):
                # the caller built an AArch64 va_list in its emulated stack: format from it on the host
                buf, cap, fmt, ap = {'__vsprintf_chk': ('x[0]', '0', 'x[3]', 'x[4]'), '__vsnprintf_chk': ('x[0]', 'x[1]', 'x[4]', 'x[5]'),
                                     'vsprintf': ('x[0]', '0', 'x[1]', 'x[2]'), 'vsnprintf': ('x[0]', 'x[1]', 'x[2]', 'x[3]')}[name]
                out.append('  x[0] = lift_vsnprintf_va((char *)%s, %s, (const char *)%s, (const void *)%s);  // %s' % (buf, cap, fmt, ap, name))
                if tail: out.append('  return RET;')
                continue
            elif re.match(r'_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC[12]IDnEEPKc$', name):
                out.append('  lift_string_lift_string((void *)x[0], (const char *)x[1]);')
            else:
                va = byname.get(name)
                pltva = int(re.search(r'0x([0-9a-f]+)', args).group(1), 16)
                if va is None and pltva not in host_imports() and re.match(r'(gl|egl)[A-Z]\w*$', name):
                    bind_host_import(pltva, name)
                if va is None and pltva in host_imports():
                    # an import the host binds by name (host_symbols.cpp): call its PLT vaddr through the table, with
                    # s0-s7 as well so float parameters (glClearColor, glUniform1f, ...) arrive
                    emit_call('0x%xUL' % pltva, -2, fret_kind(a_), name, HOST_STACK_ARGS.get(name, ()))
                    if tail: out.append('  return RET;')
                    continue
                if va is None: raise Unsupported('call target ' + name)
                if callees is not None: callees.add(va)
                # FUN_ targets (local helpers) have no signature: pass d0-d7 whole, as a typed direct call, so float
                # arguments arrive (subGuDrawArray's UV scale helper FUN_3db09c takes s0/s1)
                nf_ = 'dddddddd' if name.startswith('FUN_') else float_params(name)
                emit_call('0x%xUL' % va, nf_, fret_kind(a_), name, stack_args(name))
            if tail: out.append('  return RET;')
            continue
        if op == 'ret':
            out.append('  return RET;'); continue
        if op == 'nop': continue
        raise Unsupported('%s %s at %x' % (op, args, a))
    return out

def main():
    sz, byname = load_syms()
    lines = open(R + '/analysis/libMyGame_disasm.s').read().splitlines()
    for g in sys.argv[1:]:
        va = int(g, 16) - 0x100000
        path = R + '/native_port/lift/generated/%s.c' % g
        src = open(path).read()
        name = re.search(r'^extern "C" void (\w+)\(void\)', src, re.M).group(1)
        reg_line = re.search(r'^static lift_fn_register .*$', src, re.M).group(0)
        try:
            body = [l.replace('return RET;', 'return;') for l in translate(va, sz[va], lines, byname)]
        except Unsupported as e:
            print('%s: unsupported: %s' % (g, e)); continue
        c = ['#include "native_port/lift/ghidra_shim.h"', '#include "native_port/lift/engine_stubs.h"',
             '#include <cstdlib>', '#include <cstring>', '#include <ctime>', '#include <cmath>', '#include <cctype>', 'extern "C" void lift_delete(void *);', 'void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);',
             '// %s @ 0x%x: translated instruction by instruction from the disassembly by matching/loop/asm2c.py' % (name, va),
             '// (static data initialiser; the Ghidra decompile of it did not compile).',
             'typedef unsigned __int128 u128;', 'struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)', 'extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller', 'extern "C" uint64_t lift_sp_pass;  // the caller\'s emulated sp: its outgoing stack arguments', 'static uint64_t lift_tls[8];',
             'static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }',
             'static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }',
             'static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }',
             'static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }',
             'static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }',
             'static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }',
             'static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }',
             'static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }',
             'static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }',
             'static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }',
             'static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }',
             'static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }',
             'static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }', '',
             'extern "C" void %s(void) LIFT_C_LABEL("%s");' % (name, name),
             'extern "C" void %s(void) {' % name,
             '  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];',
             '  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;',
             '  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;'] + body + ['}', '', reg_line, '']
        open(path, 'w').write('\n'.join(c))
        print('%s: %s translated (%d statements)' % (g, name, len(body)))

def main_sinit():
    """Writes native_port/lift/static_init_port.cpp: the .init_array entries that are not InitVars registrations
    (those are handled by initvars_registry_port.cpp), translated, with lift_run_static_inits() to run them in order."""
    import subprocess
    sz, byname = load_syms()
    lines = open(R + '/analysis/libMyGame_disasm.s').read().splitlines()
    so = R + '/extracted/lib/arm64-v8a/libMyGame.so'
    rel = {}
    for l in subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-readelf', '-rW', so], capture_output=True, text=True).stdout.splitlines():
        q = l.split()
        if len(q) >= 4 and q[2] == 'R_AARCH64_RELATIVE': rel[int(q[0], 16)] = int(q[-1], 16)
    entries = [rel[0xa739a8 + 8 * k] for k in range(195)]
    starts = sorted(set(sz) | set(entries))
    import bisect
    fns, skipped = [], []
    for k, e in enumerate(entries):
        nxt = starts[bisect.bisect_right(starts, e)]
        fns.append((k, e, nxt - e))
    # index disassembly lines by address once
    addr_lines = {}
    for l in lines:
        m = re.match(r'\s*([0-9a-f]+):', l)
        if m: addr_lines[int(m.group(1), 16)] = l
    out_fns, table = [], []
    for k, e, size in fns:
        seg = [addr_lines[a] for a in range(e, e + size, 4) if a in addr_lines]
        # Entries that run an InitVars ctor are left to initvars_registry_port.cpp. Only the entry's own body, up to
        # its first ret / unconditional b, is scanned: reading further hits the next entry's code (0x2dcea8, the
        # LiteDraw ctor of Field::g_liteDrawFade, was skipped that way and its frame count stayed 0).
        own = []
        for l in seg:
            own.append(l)
            if re.search(r'\t(ret|b)\b', l) and not re.search(r'\tb\.', l): break
        if any('initvarsC' in l for l in own): continue
        callees = set()
        try:
            body = [l.replace('return RET;', 'return;') for l in translate(e, size, seg, byname, callees)]
        except Unsupported as ex:
            skipped.append((k, e, str(ex))); continue
        out_fns += ['// .init_array[%d] @ 0x%x' % (k, e), 'static void sinit_%x() {' % e,
                    '  uint64_t x[31] = {0}; u128 v[32] = {0}; alignas(16) unsigned char stack[0x400];',
                    '  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;',
                    '  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;'] + body + ['}',
                    'static const unsigned long sinit_%x_callees[] = {%s0};' % (e, ''.join('0x%xUL, ' % c for c in sorted(callees))), '']
        table.append('  {%d, 0x%xUL, &sinit_%x, sinit_%x_callees},' % (k, e, e, e))
    c = ['// Generated by matching/loop/asm2c.py --sinit: the static initialisers in libMyGame.so\'s .init_array that are',
         '// not InitVars registrations, translated instruction by instruction from the disassembly. They build the',
         '// .bss globals (std::strings, maps, engine constants) the loader would construct before JNI_OnLoad.',
         '// __cxa_atexit registrations are dropped: static destructors are not run at exit.',
         '#include "native_port/lift/ghidra_shim.h"', '#include "native_port/lift/engine_stubs.h"',
         '#include <cstdio>', '#include <cstdlib>', '#include <cstring>', '#include <unordered_map>',
         'extern "C" void lift_delete(void *);', 'void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);',
         'typedef unsigned __int128 u128;', 'struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)', 'extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller', 'extern "C" uint64_t lift_sp_pass;  // the caller\'s emulated sp: its outgoing stack arguments', 'static uint64_t lift_tls[8];',
         'static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }',
             'static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }',
             'static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }',
             'static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }',
             'static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }',
             'static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }',
             'static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }',
             'static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }',
             'static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }',
             'static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }',
             'static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }',
             'static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }',
             'static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }', ''] + out_fns + [
         'namespace { struct StaticInit { int index; unsigned long vaddr; void (*fn)(); const unsigned long *callees; }; }',
         'static const StaticInit kStaticInits[] = {'] + table + ['};', '',
         '// Runs the translated initialisers in .init_array order. An entry that calls a function with no host',
         '// definition yet is skipped (and reported with VALKYRIE_TRACE_INITVARS) rather than aborting at launch.',
         'void lift_run_static_inits() {',
         '  const bool trace = std::getenv("VALKYRIE_TRACE_INITVARS") != nullptr;',
         '  const auto &table = lift_fn_table();',
         '  int ran = 0, waiting = 0;',
         '  for (const StaticInit &s : kStaticInits) {',
         '    unsigned long missing = 0;',
         '    for (const unsigned long *c = s.callees; *c; ++c) if (table.find(*c) == table.end()) { missing = *c; break; }',
         '    if (missing) { ++waiting; if (trace) std::fprintf(stderr, "static init [%d] 0x%lx skipped: 0x%lx not lifted\\n", s.index, s.vaddr, missing); continue; }',
         '    s.fn(); ++ran;',
         '  }',
         '  std::fprintf(stderr, "static inits: %%d ran, %%d waiting, %%d not translated\\n", ran, waiting, %d);' % len(skipped),
         '}', '']
    open(R + '/native_port/lift/static_init_port.cpp', 'w').write('\n'.join(c))
    print('%d translated, %d skipped' % (len(table), len(skipped)))
    for k, e, why in skipped: print('  [%d] 0x%x: %s' % (k, e, why))

def by_name_forwarder(path, fn):
    """When a generated body exists, keep its C name and signature as a forwarder to the translation, so callers
    that link to it by name still work. Returns the forwarder lines, [] if there is no file, None if unparseable."""
    import os
    if not os.path.exists(path): return []
    lines = open(path).read().split('\n')
    try:
        brace = next(i for i, l in enumerate(lines) if l.strip() == '{')
    except StopIteration:
        return None
    end = brace
    while end > 0 and lines[end - 1].strip() == '': end -= 1
    start = end
    while start > 0 and lines[start - 1].strip() and not lines[start - 1].startswith(('#include', '//', '/*')): start -= 1
    head = ' '.join(l.strip() for l in lines[start:end])
    decls = []
    if ';' in head:
        decls = [head[:head.rindex(';') + 1]]; head = head[head.rindex(';') + 1:].strip()
    m = re.match(r'(.*?)\b(\w+)\s*\((.*)\)\s*(LIFT_C_LABEL\(.*\))?\s*$', head)
    if not m: return None
    ret = m.group(1).replace('__thiscall', '').strip()
    params = [q.strip() for q in m.group(3).split(',')] if m.group(3).strip() not in ('', 'void') else []
    xs, ds = [], []
    for q in params:
        pm = re.match(r'(.*?)(\w+)$', q)
        if not pm or '(' in q: return None
        t, n = pm.group(1).strip(), pm.group(2)
        if t == 'float': ds.append('lift_f64(lift_fbits(%s))' % n)  # float bits in the low 32 bits of d, as in s
        elif t == 'double': ds.append('(double)' + n)
        elif t.endswith('&'): xs.append('(uint64_t)(uintptr_t)&' + n)
        else: xs.append('(uint64_t)(uintptr_t)' + n if '*' in t else '(uint64_t)' + n)
    if len(xs) > 8 or len(ds) > 8: return None
    args = ', '.join(xs + ['0'] * (8 - len(xs)) + ds + ['0.0'] * (8 - len(ds)))
    call = '%s(%s)' % (fn, args)
    plain_ret = ret.replace('extern "C"', '').strip()
    if plain_ret not in ('float', 'double'): call += '.a'  # asm functions return x0:x1
    if plain_ret == 'void': body = '  %s;' % call
    elif plain_ret in ('float', 'double'): body = '  return (%s)%s;' % (plain_ret, call)
    elif '*' in plain_ret: body = '  return (%s)(uintptr_t)%s;' % (plain_ret, call)
    elif plain_ret == 'lift_vreg': body = '  uint64_t r = %s; lift_vreg v{}; memcpy(v.bytes, &r, 8); return v;' % call
    else: body = '  return (%s)%s;' % (plain_ret, call)
    return ['', '// The generated name, kept for callers that link to it by name.'] + decls + [head, '{', body, '}', '']

_CALLS = None
# Functions returning a float that no direct call site shows (reached through vtables or only by Ghidra-decompiled
# callers): each leaves s0 written right before ret and never x0.
FRET_FORCE = {0x326a40, 0x3a8e38, 0x3b2ae8, 0x3b2c5c}

def stack_size(body):
    """The emulated stack a function needs: its deepest sp descent (sub sp, ... adjustments in order) plus room, at
    least 0x4000. A frame larger than the buffer wrote below it, over the host's own locals (Field::ReturnTitleSub's
    16 KB frame crashed on Windows; Debugs::dprint's is 64 KB)."""
    cur = low = 0
    for line in body:
        for m in re.finditer(r'\bsp = sp \+ \((-?\d+)\);', line):
            cur += int(m.group(1))
            low = min(low, cur)
    need = -low + 0x400
    return max(0x4000, (need + 0xfff) & ~0xfff)

_LIDX = None
def writes_s0(va, size, lines):
    """True if, before some ret, the last instruction touching s0/d0/v0 writes it (the function leaves a float result)."""
    global _LIDX
    if _LIDX is None:
        _LIDX = {}
        for k, l in enumerate(lines):
            m = re.match(r'\s+([0-9a-f]+):', l)
            if m: _LIDX[int(m.group(1), 16)] = k
    def parse(a):
        k = _LIDX.get(a)
        m = re.match(r'\s*[0-9a-f]+:\s+(\S+)\s*(.*)$', lines[k]) if k is not None else None
        return (m.group(1), m.group(2).split('//')[0]) if m else (None, '')
    for a in range(va, va + size, 4):
        if parse(a)[0] != 'ret': continue
        b = a - 4
        while b >= va:
            op, args = parse(b)
            if op is None or op in ('ret', 'b', 'br', 'bl', 'blr'): break
            if re.search(r'\b[bhsdqv]0\b', args):
                first = args.split(',')[0].strip()
                if not op.startswith(('st', 'fcmp', 'fccmp')) and re.match(r'[sdv]0\b', first): return True
                break
            b -= 4
    return False

_PLT = None
def plt_stubs(lines):
    """Exported symbol name -> addresses of its PLT stubs (elf_symbols.txt has no @plt entries; the disassembly does)."""
    global _PLT
    if _PLT is None:
        _PLT = {}
        for l in lines:
            m = re.match(r'([0-9a-f]+) <(.+)@plt>:', l)
            if m: _PLT.setdefault(m.group(2), []).append(int(m.group(1), 16))
    return _PLT

def callers_read_float(va, lines):
    """True if some call site of `va` reads s0/d0 after the call before writing it (the function returns a float)."""
    global _CALLS
    if _CALLS is None:
        _CALLS = {}
        for k, l in enumerate(lines):
            m = re.search(r'\sbl\s+0x([0-9a-f]+)', l)
            if m: _CALLS.setdefault(int(m.group(1), 16), []).append(k)
        # calls through the PLT land on the exported symbol's PLT stub; map stub -> target via the stub name
    for k in _CALLS.get(va, []):
        for l in lines[k + 1:k + 16]:
            m = re.match(r'\s*[0-9a-f]+:\s+(\S+)\s*(.*)$', l)
            if not m: break
            op2, args2 = m.group(1), m.group(2).split('//')[0]
            if op2 == 'bl':  # passed straight on as a float argument (see returns_float)
                mn = re.search(r'<([^>@+]+)', args2)
                try:
                    if mn and float_params(mn.group(1)) not in (0, -1): return True
                except Exception:
                    pass
                break
            if op2 in ('bl', 'blr', 'ret', 'b', 'br') or op2.startswith('b.') or op2 in ('cbz', 'cbnz', 'tbz', 'tbnz'): break
            if re.search(r"\b[bhsdqv]0\b", args2):
                first = args2.split(",")[0].strip()
                if op2.startswith('st') or op2 in ('fcmp', 'fccmp') or not re.match(r"[bhsdqv]0\b", first): return True
                if re.search(r'\b[sdqv]0\b', args2[len(first):]): return True
                break
    return False

def main_fn(vaddrs):
    """Translates whole functions (by vaddr) into registered host functions asm_<vaddr> taking every argument
    register: x0-x7 and d0-d7 (a float argument arrives in the low 32 bits of its d register). Returns x0."""
    sz, byname = load_syms()
    lines = open(R + '/analysis/libMyGame_disasm.s').read().splitlines()
    rev = {a: n for n, a in byname.items()}
    for v in vaddrs:
        va = int(v, 16)
        if va not in sz:  # unnamed local function: size runs to the next symbol
            import bisect
            starts = sorted(sz); nxt = starts[bisect.bisect_right(starts, va)]
            sz[va] = nxt - va
        gpath = R + '/native_port/lift/generated/0x%x.c' % (va + 0x100000)
        gsrc = open(gpath).read() if _os.path.exists(gpath) else ''
        mg = re.search(r'^(?:extern "C" )?(float|double)\s', gsrc, re.M) if 'asm2c' not in gsrc else None
        plt = [a2 for n2, a2 in byname.items() if a2 != va and rev.get(va) and n2 == rev.get(va) + '@plt'] + (plt_stubs(lines).get(rev.get(va), []) if writes_s0(va, sz[va], lines) else [])
        fret = va in FRET_FORCE or bool(mg) or bool(re.search(r'^static float asm_', gsrc, re.M)) or callers_read_float(va, lines) or any(callers_read_float(a2, lines) for a2 in plt)
        ret_expr = 'lift_f32(v[0])' if fret else 'lift_x01{x[0], x[1]}'
        try:
            body = [l.replace('return RET;', 'return %s;' % ret_expr) for l in translate(va, sz[va], lines, byname)]
        except Unsupported as e:
            print('0x%x: unsupported: %s' % (va, e)); continue
        fn = 'asm_%x' % va
        import os  # noqa
        if os.path.exists(R + '/native_port/lift/generated/0x%x.c' % (va + 0x100000)) and '--force' not in sys.argv:
            print('0x%x: generated file exists, not overwriting' % va); continue
        vsp = ['extern "C" uint64_t lift_vsnprintf_va(char *, uint64_t, const char *, const void *);'] if any('lift_vsnprintf_va' in l for l in body) else []
        c = ['#include "native_port/lift/ghidra_shim.h"', '#include "native_port/lift/engine_stubs.h"',
             '#include <cstdlib>', '#include <cstring>', '#include <ctime>', '#include <cmath>', '#include <cctype>', 'extern "C" void lift_delete(void *);'] + vsp + [ 'void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);',
             '// %s @ 0x%x' % (rev.get(va, '?'), va),
             '// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.',
             'typedef unsigned __int128 u128;', 'struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)', 'extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller', 'extern "C" uint64_t lift_sp_pass;  // the caller\'s emulated sp: its outgoing stack arguments', 'static uint64_t lift_tls[8];',
             'static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }',
             'static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }',
             'static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }',
             'static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }',
             'static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }',
             'static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }',
             'static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }',
             'static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }',
             'static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }',
             'static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }',
             'static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }',
             'static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }',
             'static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }',
             '',
             'static %s %s(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,' % ('float' if fret else 'lift_x01', fn),
             '                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {',
             '  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};',
             '  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};',
             '  alignas(16) unsigned char stack[0x%x + 0x80];  // the top 0x80 bytes: the caller\'s stack arguments' % stack_size(body),
             '  uint64_t sp = (uint64_t)(stack + 0x%x); int fn = 0, fz = 0, fc = 0, fv = 0;' % stack_size(body),
             '  if (lift_sp_pass) { memcpy(stack + 0x%x, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }' % stack_size(body),
             '  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;'] + body + ['  return %s;' % ret_expr, '}', '',
             'static lift_fn_register lift_reg_%s(0x%xUL, (void *)&%s);' % (fn, va, fn), '']
        path = R + '/native_port/lift/generated/0x%x.c' % (va + 0x100000)
        fwd = by_name_forwarder(path, fn)
        if fwd is None and os.path.exists(path) and '--rebody' in sys.argv and 'asm2c' in open(path).read():
            old_src = open(path).read()
            mfw = re.search(r'\n(// The generated name.*?)\nstatic lift_fn_register', old_src, re.S)
            fwd = ['', mfw.group(1)] if mfw else []
            if fwd and not fret and not re.search(r'%s\([^;]*\)\.a' % fn, fwd[1]):
                fwd[1] = re.sub(r'(%s\([^;]*\))(\s*;)' % fn, r'\1.a\2', fwd[1])
        if fwd is None and os.path.exists(path):
            if '--force' not in sys.argv or 'asm2c' in open(path).read():
                print('0x%x: could not parse the existing signature, not overwriting' % va); continue
            print('0x%x: existing signature not parsed; overwriting without a by-name forwarder' % va); fwd = []
        c = [l for l in c if not l.startswith('static lift_fn_register')] + (fwd or []) + [
             'static lift_fn_register lift_reg_%s(0x%xUL, (void *)&%s);' % (fn, va, fn), '']
        open(path, 'w').write('\n'.join(c))
        print('0x%x: %s -> %s (%d statements)' % (va, rev.get(va, '?'), path.split('/')[-1], len(body)))

if __name__ == '__main__':
    if sys.argv[1:2] == ['--fn']: main_fn([a for a in sys.argv[2:] if a not in ('--force', '--rebody')]); sys.exit()
    main_sinit() if sys.argv[1:2] == ['--sinit'] else main()
