// Hand ports of two local sprintf helpers that clang emitted after Field::CFieldMessage::WaitCharSetOff (they have no
// symbols; the disassembly labels them WaitCharSetOff+0x2c / +0xd0), and of GFontManager::addStringVpProg.
//
//   0x459288  (char *buf, size_t buflen, x2, x3, ...)    -> __vsnprintf_chk(buf, 0x20, 0, buflen, "%d", ap)
//   0x45932c  (char *buf, size_t buflen, fmt, ...)       -> __vsprintf_chk(buf, 0, buflen, fmt, ap)
//   0x3b31a4  GFontManager::addStringVpProg(float, float, float, char const*)
//             -> addStringVpProgFunc(x, y, z, 0xfffff, str)
//   0x3b31b0  GFontManager::addStringVpProg(float, float, float, int, char const*) -> addStringVpProgFunc (same args)
//
// The varargs arrive in the integer registers after the fixed arguments (callers are asm2c/Ghidra code passing
// x0..x7). Only integer conversions and %s are expected here; floats are not passed by these callers.

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "native_port/lift/fn_table.h"

void GFontManager_addStringVpProgFunc(float, float, float, int, char *);

namespace {

using u64 = std::uint64_t;

// Formats fmt with integer / string arguments taken in order from args[0..count).
std::string format_int_args(const char *fmt, const u64 *args, int count) {
    std::string out;
    int next = 0;
    for (const char *p = fmt; *p != '\0'; ++p) {
        if (*p != '%') {
            out.push_back(*p);
            continue;
        }
        if (p[1] == '%') {
            out.push_back('%');
            ++p;
            continue;
        }
        // Copy one conversion spec: flags, width, precision, length, conversion.
        std::string spec = "%";
        const char *q = p + 1;
        while (*q != '\0' && std::strchr("-+ #0123456789.*hljztL", *q) != nullptr) {
            spec.push_back(*q++);
        }
        if (*q == '\0') {
            break;
        }
        const char conv = *q;
        const u64 arg = next < count ? args[next] : 0;
        ++next;
        char buf[512];
        std::string s = spec;
        // Normalise the length modifier to a 64-bit one so one u64 argument serves every integer conversion.
        while (!s.empty() && std::strchr("hljztL", s.back()) != nullptr) {
            s.pop_back();
        }
        switch (conv) {
        case 's':
            s.push_back('s');
            std::snprintf(buf, sizeof buf, s.c_str(), arg != 0 ? reinterpret_cast<const char *>(arg) : "(null)");
            break;
        case 'c':
            s.push_back('c');
            std::snprintf(buf, sizeof buf, s.c_str(), static_cast<int>(arg));
            break;
        case 'p':
            s.push_back('p');
            std::snprintf(buf, sizeof buf, s.c_str(), reinterpret_cast<void *>(arg));
            break;
        case 'd':
        case 'i': {
            const bool wide = spec.find('l') != std::string::npos || spec.find('z') != std::string::npos ||
                              spec.find('j') != std::string::npos || spec.find('t') != std::string::npos;
            s += "lld";
            const long long v = wide ? static_cast<long long>(arg) : static_cast<long long>(static_cast<int>(arg));
            std::snprintf(buf, sizeof buf, s.c_str(), v);
            break;
        }
        case 'u':
        case 'x':
        case 'X':
        case 'o': {
            const bool wide = spec.find('l') != std::string::npos || spec.find('z') != std::string::npos ||
                              spec.find('j') != std::string::npos || spec.find('t') != std::string::npos;
            s += "ll";
            s.push_back(conv);
            const unsigned long long v = wide ? arg : static_cast<unsigned long long>(static_cast<unsigned>(arg));
            std::snprintf(buf, sizeof buf, s.c_str(), v);
            break;
        }
        default:
            buf[0] = '\0';  // floats and anything unexpected
            break;
        }
        out += buf;
        p = q;
    }
    return out;
}

void store(char *dst, std::size_t cap, const std::string &s) {
    if (dst == nullptr || cap == 0) {
        return;
    }
    const std::size_t n = s.size() < cap - 1 ? s.size() : cap - 1;
    std::memcpy(dst, s.data(), n);
    dst[n] = '\0';
}

// The original's va_list starts at x4 (it spills x4..x7 and sets __gr_offs = -0x20): it has four named arguments,
// like __snprintf_chk(buf, maxlen, flag, slen, ...) without the format. Callers set x1 = -1 and the number in x4;
// x2 and x3 hold leftovers (reading them showed e.g. "You earned 1800592016Event EXP.").
long fieldmsg_snprintf_d(u64 buf, u64 /*buflen*/, u64 /*a2*/, u64 /*a3*/, u64 a4, u64 a5, u64 a6, u64 a7) {
    const u64 args[] = {a4, a5, a6, a7};
    const std::string s = format_int_args("%d", args, 4);
    store(reinterpret_cast<char *>(buf), 0x20, s);
    return static_cast<long>(s.size());
}

long fieldmsg_sprintf(u64 buf, u64 buflen, u64 fmt, u64 a3, u64 a4, u64 a5, u64 a6, u64 a7) {
    const u64 args[] = {a3, a4, a5, a6, a7};
    const std::string s = format_int_args(reinterpret_cast<const char *>(fmt), args, 5);
    // buflen is the destination's object size (__builtin_object_size), -1 when unknown.
    const std::size_t cap = buflen == ~u64{0} ? s.size() + 1 : static_cast<std::size_t>(buflen);
    store(reinterpret_cast<char *>(buf), cap, s);
    return static_cast<long>(s.size());
}

void gfont_add_string_vp_prog(float x, float y, float z, const char *str) {
    GFontManager_addStringVpProgFunc(x, y, z, 0xfffff, const_cast<char *>(str));
}

void gfont_add_string_vp_prog_i(float x, float y, float z, int group, const char *str) {
    GFontManager_addStringVpProgFunc(x, y, z, group, const_cast<char *>(str));
}

}  // namespace

static lift_fn_register lift_reg_fieldmsg_snprintf_d(0x459288UL, reinterpret_cast<void *>(&fieldmsg_snprintf_d));
static lift_fn_register lift_reg_fieldmsg_sprintf(0x45932cUL, reinterpret_cast<void *>(&fieldmsg_sprintf));
static lift_fn_register lift_reg_gfont_add_string_vp_prog(0x3b31a4UL,
                                                          reinterpret_cast<void *>(&gfont_add_string_vp_prog));
static lift_fn_register lift_reg_gfont_add_string_vp_prog_i(0x3b31b0UL,
                                                            reinterpret_cast<void *>(&gfont_add_string_vp_prog_i));
