#!/usr/bin/env python3
"""Rewrites the native_port sources for Windows x64 into a build folder (the originals stay as they are).

The lifted code is written for LP64 hosts with the AAPCS64 calling convention. Windows differs in both:
  * long is 32 bits: long / unsigned long become long long, and the UL / L literal suffixes and %lx formats follow.
  * the calling convention: function pointers are taken and called through win/lift_abi.h (see the comment there).
Mach-O asm labels also lose their leading underscore, and mangled names in them follow the wider long.

Usage: translate_sources.py <native_port folder> <output folder>    Only changed files are rewritten.
"""
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

DIRS = ['lift', 'src', 'audio', 'ps1', 'movie', 'tests', 'host_compat', 'third_party', 'win']
EXTS = ('.c', '.cpp', '.h', '.inc')
VERBATIM = ('third_party', 'win')  # copied as they are

TOKEN = re.compile(r'''
    (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<raw>R"(?P<delim>[^()\s\\]{0,16})\(.*?\)(?P=delim)")
  | (?P<string>"(?:\\.|[^"\\\n])*")
  | (?P<char>'(?:\\.|[^'\\\n])+')
  | (?P<longlong>\blong\s+long\b|\blong\s+double\b)
  | (?P<long>\blong\b)
  | (?P<num>\b(?:0[xX][0-9a-fA-F']+|0[bB][01']+|[0-9][0-9']*)(?:[uU]?[lL]|[lL][uU])\b)
  | (?P<func>\b(?:strtoul|strtol|labs|atol|lround|lroundf|lrintf?|LONG_MAX|LONG_MIN|ULONG_MAX|__builtin_(?:ctz|clz|popcount|ffs)l)\b)
''', re.S | re.X)

FUNCS = {'strtoul': 'strtoull', 'strtol': 'strtoll', 'labs': 'llabs', 'atol': 'atoll', 'lround': 'llround',
         'lroundf': 'llroundf', 'lrint': 'llrint', 'lrintf': 'llrintf', 'LONG_MAX': 'LLONG_MAX', 'LONG_MIN': 'LLONG_MIN',
         'ULONG_MAX': 'ULLONG_MAX'}
FORMAT = re.compile(r'(%[-+ #0]*(?:\*|\d+)?(?:\.(?:\*|\d+))?)l([diouxX])')


def mangled(name):
    """Itanium name with long parameters -> long long (l -> x, m -> y in the parameter list only)."""
    if not name.startswith('_Z'):
        return name
    i = 2
    out = '_Z'
    nested = name[i:i + 1] == 'N'
    if nested:
        out += 'N'
        i += 1
    while i < len(name) and name[i].isdigit():
        m = re.match(r'\d+', name[i:])
        n = int(m.group())
        out += m.group() + name[i + m.end():i + m.end() + n]
        i += m.end() + n
        if not nested:
            break
    if nested and name[i:i + 1] == 'E':
        out += 'E'
        i += 1
    while i < len(name):  # parameters
        m = re.match(r'\d+', name[i:])
        if m:
            n = int(m.group())
            out += m.group() + name[i + m.end():i + m.end() + n]
            i += m.end() + n
        else:
            out += {'l': 'x', 'm': 'y'}.get(name[i], name[i])
            i += 1
    return out


def sub_token(m):
    kind = m.lastgroup
    text = m.group()
    if kind == 'delim':
        return text
    if kind == 'long':
        return 'long long'
    if kind == 'num':
        body = text.rstrip('uUlL')
        return body + ('ULL' if 'u' in text[len(body):].lower() else 'LL')
    if kind == 'func':
        return FUNCS.get(text) or text + 'l'
    if kind == 'string':
        return FORMAT.sub(r'\1ll\2', text)
    return text


def close_paren(s, i):
    """Index of the parenthesis closing the one at s[i]."""
    depth = 0
    while i < len(s):
        c = s[i]
        if c == '"':
            i += 1
            while s[i] != '"':
                i += 2 if s[i] == '\\' else 1
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


CALLABLE_ALIAS = re.compile(r'(\busing\s+\w+\s*=\s*)([^;=]*?\(\*\)\s*\([^;]*?\))\s*;', re.S)
RCAST = re.compile(r'\breinterpret_cast<')
C_FNCAST = re.compile(r'\(\(((?:lift_x01|void|int|long long|uint64_t|float) \(\*\)\([^()]*\))\)(lift_resolve\()')
WORD_CAST = re.compile(r'reinterpret_cast<\s*(?:unsigned long long|std::uint64_t|uint64_t|std::uintptr_t|uintptr_t|long long)\s*>'
                       r'\((?=&[A-Za-z_]\w*(?:<[^<>]*>)?\))')
ZLIB_C = r'inflate|inflateEnd|inflateReset|inflateReset2|inflateResetKeep|inflateInit_|inflateInit2_|adler32|crc32|uncompress'


def balance_resolve(s):
    """Closes the parenthesis that C_FNCAST opened around lift_resolve(E)."""
    out, i = [], 0
    for m in re.finditer(r'\(lift_rcast<[^;]*?>\(lift_resolve\(', s):
        end = close_paren(s, m.end() - 1)
        out.append(s[i:end + 1] + ')')
        i = end + 1
    return ''.join(out) + s[i:]


THUNK = re.compile(r'\bvoid (thunk_\w+)\([^)]*\)\s*\{\s*lift_icall\((?:lift_fnptr\(|\(void \*\))(&\w+)\)?[^;]*\);\s*return;\s*\}')


def forward_thunks(s):
    """Registers "void thunk(...) { lift_icall(slot, ...); return; }" as a jump to the slot's target."""
    for name, slot in THUNK.findall(s):
        reg = re.compile(r'(?m)^(static lift_fn_register \w+\([^,]+, )lift_fnptr\((static_cast<[^\n]*>\(&%s\))\)\);' % name)
        adapter = ('static void adapt_%s(void *, lift_regs &r) {\n'
                   '    void *fn = lift_resolve(*reinterpret_cast<unsigned long long *>(%s));\n'
                   '    const lift_adapter a = lift_adapter_find(fn);\n'
                   '    if (a == nullptr) lift_adapter_missing(fn);\n'
                   '    a(fn, r);\n'
                   '}\n') % (name, slot)
        s = reg.sub(lambda m: adapter + '%slift_thunk((void *)%s, &adapt_%s));' % (m.group(1), m.group(2), name), s)
    return s


# An asm2c call site lists only the d registers it guessed the callee reads; on arm64 the rest are still in the
# registers. The register block here starts at zero, so pass all eight.
ASM_CALL = re.compile(r'(lift_call_args<lift_x01>\([^;]*?x\[7\])((?:, lift_f(?:32|64)\(v\[\d\]\))*)(\); x\[0\] = r_\.a;)')


def pass_all_float_registers(m):
    listed = m.group(2).count('lift_f')
    return m.group(1) + m.group(2) + ''.join(', lift_f64(v[%d])' % i for i in range(listed, 8)) + m.group(3)


def rewrite(path, s):
    s = TOKEN.sub(sub_token, s)
    s = re.sub(r'(__asm__\(")_([A-Za-z_]\w*)("\))', lambda m: m.group(1) + mangled(m.group(2)) + m.group(3), s)
    s = s.replace('std::rename(', 'lift_win_rename(')
    if '/lift/' not in path and '/src/' not in path and '/tests/' not in path:
        return s
    name = os.path.basename(path)
    if name in ('ghidra_shim.h', 'host_c_bridge.h'):
        # zlib by name: Android's z_stream and uLong are wider than this host's (win/zlib_win64.cpp converts).
        s = re.sub(r'LIFT_C_LABEL\("(%s)"\)' % ZLIB_C, r'LIFT_C_LABEL("lift_win_\1")', s)
    if name == 'host_symbols.cpp':
        # The imports bind through win/host_functions.cpp's table, under a name of its own: on Linux the host's dlsym
        # stays the C library's (SDL and the GL drivers load through it).
        s = s.replace('dlsym(RTLD_DEFAULT,', 'lift_host_dlsym(RTLD_DEFAULT,')
        s = s.replace('#include <dlfcn.h>', '#include <dlfcn.h>\nextern "C" void *lift_host_dlsym(void *, const char *);', 1)
    if name == 'zlib_host_port.cpp':
        s = s.replace('#include <zlib.h>', '#include "native_port/win/zlib_win64.h"')
        s = re.sub(r'reinterpret_cast<void \*>\(&(\w+)\)', r'reinterpret_cast<void *>(&lift_win_\1)', s)
    if name in ('zlib_inflate.cpp', 'zlib_tables.cpp'):
        return s
    if name == 'trap_stubs.cpp':
        # A caller declares this with "unsigned long", another type than the body's ulong elsewhere; here both are
        # long long, so the body exists and its abort stub would be a second definition.
        s = re.sub(r'(?m)^extern "C" void (lift_trap_\d+)\(void\)[^\n]*cocos2d_unzGoToFirstFile64[^\n]*\n', '', s)
    # Function addresses.
    s = re.sub(r'\breinterpret_cast<(?:const\s+)?void\s*\*>\((?=\s*(?:&[A-Za-z_]|\+\[|static_cast<[^;]*?\(\*\)))', 'lift_fnptr(', s)
    s = WORD_CAST.sub('lift_fnword(', s)
    out = []
    i = 0
    for m in re.finditer(r'\(void \*\)(?=(?:&(?:asm_|FUN_|lift_|cocos2d_)?\w+\)|static_cast<[^;]*?\(\*\)))', s):
        # "(void *)&f)" or "(void *)static_cast<T>(&f))": the operand runs to the end of the enclosing argument.
        j = m.end()
        depth = 0
        k = j
        while k < len(s):
            c = s[k]
            if c == '(':
                depth += 1
            elif c == ')':
                if depth == 0:
                    break
                depth -= 1
            elif c == ',' and depth == 0 and '<' not in s[j:k]:
                break
            k += 1
        out.append(s[i:m.start()] + 'lift_fnptr(' + s[j:k] + ')')
        i = k
    s = ''.join(out) + s[i:]
    if '/lift/generated/' in path:
        s = forward_thunks(s)
    if '/lift/' in path:
        s = ASM_CALL.sub(pass_all_float_registers, s)
    # Indirect calls.
    s = CALLABLE_ALIAS.sub(r'\1lift_callable<\2>;', s)
    # ((SIG)lift_resolve(E))(args) -> (lift_rcast<SIG>(lift_resolve(E)))(args)
    s = C_FNCAST.sub(lambda m: '(lift_rcast<%s>%s' % (m.group(1), m.group(2)[len('lift_resolve'):].replace('(', '(lift_resolve(')), s)
    s = balance_resolve(s)
    s = RCAST.sub('lift_rcast<', s)
    return s


def one(job):
    src, dst, verbatim = job
    with open(src, encoding='utf-8', errors='surrogateescape', newline='') as f:
        text = f.read()
    if not verbatim:
        text = rewrite(src.replace('\\', '/'), text)
    try:
        with open(dst, encoding='utf-8', errors='surrogateescape', newline='') as f:
            if f.read() == text:
                return 0
    except OSError:
        pass
    with open(dst, 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
        f.write(text)
    return 1


def main():
    root, out = sys.argv[1], sys.argv[2]
    script_time = os.path.getmtime(__file__)
    jobs, wanted = [], set()
    for d in DIRS:
        for base, dirs, files in os.walk(os.path.join(root, d)):
            rel = os.path.relpath(base, root)
            os.makedirs(os.path.join(out, rel), exist_ok=True)
            for f in files:
                if f.startswith('._') or not f.endswith(EXTS):
                    continue
                src, dst = os.path.join(base, f), os.path.join(out, rel, f)
                wanted.add(os.path.normcase(dst))
                # A stamp beside the output would double the file count: compare times, then contents.
                try:
                    if os.path.getmtime(dst) > max(os.path.getmtime(src), script_time):
                        continue
                except OSError:
                    pass
                jobs.append((src, dst, d in VERBATIM))
    # Sources deleted from the tree also leave the copy.
    for d in DIRS:
        for base, dirs, files in os.walk(os.path.join(out, d)):
            for f in files:
                p = os.path.join(base, f)
                if os.path.normcase(p) not in wanted:
                    os.remove(p)
    changed = 0
    if len(jobs) > 200:
        with ProcessPoolExecutor(min(16, os.cpu_count() or 4)) as pool:
            changed = sum(pool.map(one, jobs, chunksize=64))
    else:
        changed = sum(map(one, jobs))
    print('translated sources: %d checked, %d rewritten' % (len(jobs), changed))


if __name__ == '__main__':
    main()
