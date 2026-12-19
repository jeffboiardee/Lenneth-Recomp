#!/usr/bin/env python3
"""Generate native_port/lift/std_function_port.cpp: host bodies for libc++ std::function __func vtable methods.

usage: gen_stdfunc.py [--report]

The lifter skips libc++ members, so none of the binary's std::function __func methods (clone, destroy,
operator(), target, ...) have bodies. This script reads every _ZTVNSt6__ndk110__function6__func vtable from
analysis/elf_symbols.txt and its slots from analysis/relocs_all.txt, checks each slot's disassembly in
analysis/libMyGame_full.dis against the trivial libc++ patterns, and emits generic registrations:

  slot 0 ~__func (D2)          `ret`                          -> no-op
  slot 1 ~__func (D0)          `b operator delete`            -> ::operator delete(this)
  slot 2 __clone()             operator new(N) + field copies -> new N bytes, memcpy
  slot 3 __clone(__base*)      field copies only              -> memcpy into the given storage
  slot 4 destroy               `ret`                          -> no-op
  slot 5 destroy_deallocate    `b operator delete`            -> ::operator delete(this)
  slot 6 operator()            std::bind of a member pointer  -> Itanium PMF call with the typed signature
  slot 7 target(type_info)     compare against a GOT slot     -> &functor or null
  slot 8 target_type()         load a GOT slot                -> the type_info address

A slot whose code does not match its pattern is listed in the report and left unregistered, so reaching it
stops with "no host function registered" and it gets a hand port. Lambdas' operator() always needs one.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
CXXFILT = '/opt/homebrew/opt/llvm/bin/llvm-cxxfilt'
OUT = os.path.join(ROOT, 'native_port', 'lift', 'std_function_port.cpp')
DIS = os.path.join(ROOT, 'analysis', 'libMyGame_full.dis')

DELETE_PLT = '0x2bf7c0'  # operator delete(void*)
NEW_PLT = '0x2bd340'     # operator new(unsigned long)


def load_vtables():
    vts = []
    with open(os.path.join(ROOT, 'analysis', 'elf_symbols.txt')) as f:
        for line in f:
            parts = line.split()
            if len(parts) >= 8 and parts[7].startswith('_ZTVNSt6__ndk110__function6__func'):
                vts.append((int(parts[1], 16), int(parts[2]), parts[7]))
    return vts


def load_relocs():
    rel = {}
    rx = re.compile(r'^([0-9a-f]{16})\s+[0-9a-f]+\s+R_AARCH64_RELATIVE\s+([0-9a-f]+)')
    abs64 = re.compile(r'^([0-9a-f]{16})\s+[0-9a-f]+\s+R_AARCH64_ABS64\s+([0-9a-f]+)\s+\S+\s+\+\s+([0-9a-f]+)')
    with open(os.path.join(ROOT, 'analysis', 'relocs_all.txt')) as f:
        for line in f:
            m = rx.match(line)
            if m:
                rel[int(m.group(1), 16)] = int(m.group(2), 16)
                continue
            m = abs64.match(line)
            if m:  # weak (exported) slots: symbol value + addend
                rel[int(m.group(1), 16)] = int(m.group(2), 16) + int(m.group(3), 16)
    return rel


def load_bodies(addrs):
    """Instructions from each slot address to its first terminator (ret, b, br). Identical-code folding leaves
    some slot targets without a symbol of their own, so bodies are found by address, not by symbol header."""
    want = set(addrs)
    bodies = {}
    open_bodies = []
    ins = re.compile(r'^\s+([0-9a-f]+):\s+(.*)$')
    with open(DIS) as f:
        for line in f:
            m = ins.match(line)
            if not m:
                continue
            addr = int(m.group(1), 16)
            if addr in want:
                bodies[addr] = []
                open_bodies.append(addr)
            if not open_bodies:
                continue
            text = re.sub(r'\s+', ' ', m.group(2).split('//')[0]).strip()
            text = re.sub(r' <[^>]*>', '', text)
            for o in open_bodies:
                bodies[o].append((addr, text))
            if text == 'ret' or text.startswith('b ') or text.startswith('br '):
                open_bodies = []
    return bodies


def hand_registered():
    """Vaddrs registered by hand ports (any lift/*.cpp except the generated output)."""
    import glob
    seen = set()
    for path in glob.glob(os.path.join(ROOT, 'native_port', 'lift', '*.cpp')):
        if os.path.abspath(path) == OUT:
            continue
        text = open(path).read()
        consts = dict((k, int(v, 16)) for k, v in re.findall(r'constexpr unsigned long (\w+) = (0x[0-9a-fA-F]+)', text))
        for arg in re.findall(r'lift_fn_register\s+\w+\s*\(\s*([\w]+)', text):
            if arg.startswith('0x'):
                seen.add(int(arg.rstrip('UuLl'), 16))
            elif arg in consts:
                seen.add(consts[arg])
    # Lifted bodies that are compiled in (some lambda bodies outside libc++ were lifted as ordinary functions).
    cm = open(os.path.join(ROOT, 'native_port', 'CMakeLists.txt')).read()
    pending = os.path.join(ROOT, 'native_port', 'lift', 'excluded_pending.txt')
    excluded = set(int(x, 16) for x in re.findall(r'\b0x[0-9a-f]{6}\b', cm + (open(pending).read() if os.path.exists(pending) else '')))
    for path in glob.glob(os.path.join(ROOT, 'native_port', 'lift', 'generated', '0x*.c')):
        ghidra = int(os.path.basename(path)[:-2], 16)
        if ghidra not in excluded:
            seen.add(ghidra - 0x100000)
    return seen


def demangle(names):
    out = subprocess.run([CXXFILT], input='\n'.join(names), capture_output=True, text=True).stdout
    return out.split('\n')


def split_top(s, sep=','):
    parts, depth, cur = [], 0, ''
    for ch in s:
        if ch in '<(':
            depth += 1
        elif ch in '>)':
            depth -= 1
        if ch == sep and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        parts.append(cur.strip())
    return parts


def template_args(name, prefix):
    i = name.index(prefix) + len(prefix)
    depth, j = 1, i
    while depth:
        if name[j] == '<':
            depth += 1
        elif name[j] == '>':
            depth -= 1
        j += 1
    return split_top(name[i:j - 1])


def parse_sig(sig):
    """'bool (cocos2d::Touch*, cocos2d::Event*)' -> ('bool', ['cocos2d::Touch*', ...])."""
    i = sig.index('(')
    ret = sig[:i].strip()
    args = [a for a in split_top(sig[i + 1:sig.rindex(')')]) if a and a != 'void']
    return ret, args


# Enums passed by value (int-sized, integer registers).
ENUM_TYPES = {'cocos2d::EventKeyboard::KeyCode'}

INT_TYPES = {'bool', 'int', 'unsigned int', 'long', 'unsigned long', 'short', 'unsigned short', 'char',
             'unsigned char', 'signed char'}


def arg_spec(t):
    """C++ template argument for one parameter: Val<T> derefs the A&& pointer, Ref passes a reference through."""
    t = t.strip()
    if t.endswith('&'):
        return 'Ref'
    if t.endswith('*'):
        return 'Val<void *>'
    if t in ('float', 'double'):
        return 'Val<%s>' % t
    if t in INT_TYPES:
        return 'Val<%s>' % t
    if t in ENUM_TYPES:
        return 'Val<int>'
    if re.match(r'^[\w:]+$', t) and t.split('::')[-1][:1].isupper():
        return None  # class or enum by value: needs a look
    return None


def ret_spec(t):
    t = t.strip()
    if t == 'void':
        return 'void'
    if t.endswith('*'):
        return 'void *'
    if t in ('float', 'double') or t in INT_TYPES:
        return t
    return None


def is_ret(body):
    return [x for _, x in body] == ['ret']


def is_tail_delete(body):
    return [x for _, x in body] == ['b ' + DELETE_PLT]


COPY_RE = re.compile(r'^(ldr|ldur|ldp|str|stur|stp|add|adrp|mov|ret) ')


def clone_size(body):
    ops = [x for _, x in body]
    calls = [x for x in ops if x.startswith('bl ') or x.startswith('b ') or x.startswith('blr') or x.startswith('br')]
    if calls != ['bl ' + NEW_PLT]:
        return None
    k = ops.index('bl ' + NEW_PLT)
    m = re.match(r'mov w0, #0x([0-9a-f]+)$', ops[k - 1]) or (k > 1 and re.match(r'mov w0, #0x([0-9a-f]+)$', ops[k - 2]))
    if not m:
        return None
    rest = ops[k + 1:]
    if not all(COPY_RE.match(x + ' ') or x == 'ret' for x in rest):
        return None
    return int(m.group(1), 16)


def is_copy_only(body):
    ops = [x for _, x in body]
    return ops[-1] == 'ret' and all(COPY_RE.match(x + ' ') or x == 'ret' for x in ops)


def got_slot(body):
    """adrp xN, PAGE; ldr xN, [xN, #off] -> PAGE + off."""
    ops = [x for _, x in body]
    for i, x in enumerate(ops):
        m = re.match(r'adrp (x\d+), 0x([0-9a-f]+)$', x)
        if not m:
            continue
        for y in ops[i + 1:i + 4]:
            n = re.match(r'ldr (x\d+), \[%s, #0x([0-9a-f]+)\]$' % m.group(1), y)
            if n:
                return int(m.group(2), 16) + int(n.group(2), 16)
    return None


def local_addr(body):
    """adrp xN, PAGE; add xN, xN, #off -> PAGE + off (a local typeinfo or its name)."""
    ops = [x for _, x in body]
    for i, x in enumerate(ops):
        m = re.match(r'adrp (x\d+), 0x([0-9a-f]+)$', x)
        if m and i + 1 < len(ops):
            n = re.match(r'add %s, %s, #0x([0-9a-f]+)$' % (m.group(1), m.group(1)), ops[i + 1])
            if n:
                return int(m.group(2), 16) + int(n.group(1), 16)
    return None


def target_local_ok(body):
    ops = [x for _, x in body]
    return (len(ops) == 7 and ops[0] == 'ldr x8, [x1, #0x8]' and ops[3] == 'add x10, x0, #0x8'
            and ops[5] == 'csel x0, x10, xzr, eq' and ops[6] == 'ret' and local_addr(body) is not None)


def target_type_local_ok(body):
    ops = [x for _, x in body]
    return len(ops) == 3 and ops[2] == 'ret' and local_addr(body) is not None


def target_ok(body):
    ops = [x for _, x in body]
    return (len(ops) == 7 and ops[1].startswith('ldr x8, [x1, #0x8]') and ops[3] == 'add x10, x0, #0x8'
            and ops[5] == 'csel x0, x10, xzr, eq' and ops[6] == 'ret')


def target_type_ok(body):
    ops = [x for _, x in body]
    return len(ops) == 3 and ops[2] == 'ret' and got_slot(body) is not None


# operator() of __bind<R (C::*)(A...), C*, _1, ..., _n>: ldp x9, x8, [x0, #0x10]; ldr xF, [x0, #0x8];
# add x0, x8, x9, asr #1; tbz w9, #0, ...; ldr x8, [x0]; ldr xF, [x8, xF]; then argument loads; br xF.
def pmf_ok(body):
    ops = [x for _, x in body]
    if len(ops) < 7 or ops[0] != 'ldp x9, x8, [x0, #0x10]' or not re.match(r'ldr x\d+, \[x0, #0x8\]$', ops[1]):
        return False
    if ops[2] != 'add x0, x8, x9, asr #1' or not ops[3].startswith('tbz w9, #0x0'):
        return False
    return ops[-1].startswith('br x')


IMAGE = os.path.join(ROOT, 'build', 'data', 'libmygame_image.bin')
IMAGE_LO = 0x2d8820


CODE_END = 0x9c0000  # first address past .text: code pointers in the data image are below this


def discover_vtables(rel, known):
    """__func vtables without symbols (lambdas in stripped code): any vtable slot -8 that points at a typeinfo whose
    name string (typeinfo +8) starts with NSt6__ndk110__function6__func. Returns (vaddr, size, mangled _ZTV name)."""
    data = open(IMAGE, 'rb').read()

    def cstr(vaddr):
        off = vaddr - IMAGE_LO
        if off < 0 or off >= len(data):
            return None
        end = data.find(b'\0', off)
        return data[off:end].decode('latin-1')

    found = []
    seen_ti = {}
    for loc, val in rel.items():
        name_ptr = rel.get(val + 8)
        if name_ptr is None:
            continue
        if val not in seen_ti:
            n = cstr(name_ptr)
            seen_ti[val] = n if n and n.startswith('NSt6__ndk110__function6__funcI') else None
        n = seen_ti[val]
        if n is None:
            continue
        vtable = loc - 8  # offset-to-top, typeinfo, then the address point
        if vtable in known or rel.get(loc + 8) is None:
            continue
        # the slot after the typeinfo must be a code address (filters typeinfo pointers held elsewhere)
        if rel[loc + 8] >= CODE_END:
            continue
        found.append((vtable, 0x58, '_ZTV' + n))
    return found


def main():
    report = '--report' in sys.argv
    vts = load_vtables()
    rel = load_relocs()
    vts += discover_vtables(rel, set(v[0] for v in vts))
    names = demangle([v[2] for v in vts])
    slots = {}
    for (vaddr, size, sym), dem in zip(vts, names):
        n = (size - 0x10) // 8
        slots[vaddr] = [rel.get(vaddr + 0x10 + 8 * i) for i in range(n)]
    bodies = load_bodies([a for s in slots.values() for a in s if a])

    regs = {}      # addr -> (expr, comment)
    problems = []
    hand = hand_registered()

    def reg(addr, expr, comment):
        if addr in hand:
            return  # a hand port in native_port/lift already owns this vaddr
        if addr in regs and regs[addr][0] != expr:
            problems.append('0x%x: conflicting generic bodies %s / %s' % (addr, regs[addr][0], expr))
            return
        regs[addr] = (expr, comment)

    for (vaddr, size, sym), dem in zip(vts, names):
        s = slots[vaddr]
        func_name = dem.replace('vtable for ', '')
        args = template_args(func_name, '__func<')
        functor, sig = args[0], args[-1]
        short = re.sub(r'std::__ndk1::', '', functor)
        short = re.sub(r'placeholders::__ph<(\d)> const&', r'_\1', short)[:150]
        if len(s) != 9 or not all(s):
            problems.append('vtable 0x%x: unexpected layout (%d slots)' % (vaddr, len(s)))
            continue
        b = [bodies.get(a, []) for a in s]
        tag = '%s' % short

        (reg(s[0], 'noop', tag) if is_ret(b[0]) else problems.append('0x%x D2 not trivial: %s' % (s[0], tag)))
        (reg(s[1], 'del', tag) if is_tail_delete(b[1]) else problems.append('0x%x D0 not trivial: %s' % (s[1], tag)))
        n = clone_size(b[2])
        if n is None:
            problems.append('0x%x __clone() not trivial: %s' % (s[2], tag))
        else:
            reg(s[2], 'clone<0x%x>' % n, tag)
            if is_copy_only(b[3]):
                reg(s[3], 'clone_into<0x%x>' % n, tag)
            else:
                problems.append('0x%x __clone(p) not trivial: %s' % (s[3], tag))
        (reg(s[4], 'noop', tag) if is_ret(b[4]) else problems.append('0x%x destroy not trivial: %s' % (s[4], tag)))
        (reg(s[5], 'del', tag) if is_tail_delete(b[5]) else problems.append('0x%x destroy_deallocate not trivial: %s' % (s[5], tag)))

        # operator()
        ret, params = parse_sig(sig)
        bind_ok = False
        if functor.startswith('std::__ndk1::__bind<'):
            bargs = template_args(functor, '__bind<')
            pmf, bound = bargs[0], bargs[1:]
            phs = ['std::__ndk1::placeholders::__ph<%d> const&' % (i + 1) for i in range(len(params))]
            bind_ok = '::*)' in pmf and len(bound) == len(params) + 1 and bound[1:] == phs and bound[0].endswith('*')
        rs = ret_spec(ret)
        specs = [arg_spec(p) for p in params]
        if bind_ok and pmf_ok(b[6]) and rs is not None and None not in specs:
            reg(s[6], 'pmf_call<%s>' % ', '.join([rs] + specs), tag)
        else:
            problems.append('0x%x operator() needs a hand port: %s  [%s]' % (s[6], tag, sig))

        g = got_slot(b[7])
        if target_ok(b[7]) and g:
            reg(s[7], 'target<0x%x>' % g, tag)
        elif target_local_ok(b[7]):
            reg(s[7], 'target_local<0x%x>' % local_addr(b[7]), tag)
        else:
            problems.append('0x%x target not trivial: %s' % (s[7], tag))
        if target_type_ok(b[8]):
            reg(s[8], 'target_type<0x%x>' % got_slot(b[8]), tag)
        elif target_type_local_ok(b[8]):
            reg(s[8], 'target_type_local<0x%x>' % local_addr(b[8]), tag)
        else:
            problems.append('0x%x target_type not trivial: %s' % (s[8], tag))

    if report:
        for p in problems:
            print(p)
        print('%d registrations, %d problems' % (len(regs), len(problems)))
        return

    lines = [HEADER]
    for addr in sorted(regs):
        expr, comment = regs[addr]
        lines.append('REG(0x%x, %s);  // %s' % (addr, expr, comment.replace('*/', '* /')))
    lines.append('')
    lines.append('// Not registered (need hand ports):')
    for p in problems:
        lines.append('//   ' + p)
    lines.append('')
    with open(OUT, 'w') as f:
        f.write('\n'.join(lines))
    print('wrote %s: %d registrations, %d left for hand ports' % (os.path.relpath(OUT, ROOT), len(regs), len(problems)))
    for p in problems:
        print('  ' + p)


HEADER = r'''// Generated by matching/loop/gen_stdfunc.py. Do not edit by hand: change the generator and re-run it.
//
// Host bodies for libc++ std::function __func vtable methods. The lifter skips libc++ members, so these
// had no bodies. Every registration below was checked against the slot's disassembly by the generator (see its
// docstring for the patterns); slots that did not match are listed at the end and left for hand ports.
#include <cstdio>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

namespace {

// ~__func (D2) and destroy(): the functor is trivially destructible.
void noop(void *) {}

// ~__func (D0) and destroy_deallocate(): `b operator delete`.
void del(void *self) { ::operator delete(self); }

// __clone(): operator new(N), then a copy of the vptr and the functor.
template <unsigned long N>
void *clone(const void *self) {
    void *p = ::operator new(N);
    std::memcpy(p, self, N);
    return p;
}

// __clone(__base*): the same copy into caller-provided storage.
template <unsigned long N>
void clone_into(const void *self, void *dst) {
    std::memcpy(dst, self, N);
}

// target(type_info const&): the functor's address when the type_info name pointer matches the one in the GOT slot.
template <unsigned long Got>
const void *target(const unsigned char *self, const unsigned char *type_info) {
    const unsigned long want = *reinterpret_cast<const unsigned long *>(&LIFT_DATA_AT(Got));
    const unsigned long have = *reinterpret_cast<const unsigned long *>(type_info + 8);
    return have == want ? self + 8 : nullptr;
}

// target() for a local functor type: the name string is addressed directly instead of through the GOT.
template <unsigned long Name>
const void *target_local(const unsigned char *self, const unsigned char *type_info) {
    const unsigned long want = reinterpret_cast<unsigned long>(&LIFT_DATA_AT(Name));
    const unsigned long have = *reinterpret_cast<const unsigned long *>(type_info + 8);
    return have == want ? self + 8 : nullptr;
}

// target_type() for a local functor type: the type_info object itself.
template <unsigned long TypeInfo>
const void *target_type_local(const void *) {
    return &LIFT_DATA_AT(TypeInfo);
}

// target_type(): the type_info address held in the GOT slot.
template <unsigned long Got>
const void *target_type(const void *) {
    return *reinterpret_cast<void *const *>(&LIFT_DATA_AT(Got));
}

// operator() parameters arrive as A&& (a pointer to the value) for value types, and as the reference itself for
// reference types; both reach the member function as the value / the same reference.
template <typename T>
struct Val {
    using In = T *;
    using Out = T;
    static T get(T *p) { return *p; }
};
struct Ref {
    using In = void *;
    using Out = void *;
    static void *get(void *p) { return p; }
};

// operator() of __bind<R (C::*)(A...), C*, _1, ..., _n>: functor at +8 is {ptr, adj} then the bound object.
// ARM64 Itanium member pointers: this += adj >> 1; adj & 1 means ptr is a vtable offset.
template <typename R, typename... P>
R pmf_call(unsigned char *self, typename P::In... args) {
    const unsigned long ptr = *reinterpret_cast<unsigned long *>(self + 0x8);
    const long adj = *reinterpret_cast<long *>(self + 0x10);
    unsigned char *obj = *reinterpret_cast<unsigned char **>(self + 0x18) + (adj >> 1);
    unsigned long fn = ptr;
    if ((adj & 1) != 0) {
        const unsigned long vptr = *reinterpret_cast<unsigned long *>(obj);
        fn = *reinterpret_cast<unsigned long *>(vptr + ptr);
    }
    return reinterpret_cast<R (*)(void *, typename P::Out...)>(lift_resolve(fn))(obj, P::get(args)...);
}

}  // namespace

#define REG(addr, ...) static lift_fn_register lift_reg_stdfn_##addr(addr##UL, reinterpret_cast<void *>(&__VA_ARGS__))
'''

if __name__ == '__main__':
    main()
