// Host formatting for translated code that calls __vsprintf_chk / __vsnprintf_chk / vsprintf / vsnprintf with an
// AArch64 va_list it built itself (the sprintf-style helpers clang emitted all over the game). The va_list lives in
// the translated function's emulated stack, which is host memory, so its fields can be read directly:
//
//   struct { void *stack; void *gr_top; void *vr_top; int32_t gr_offs; int32_t vr_offs; }
//
// An integer argument comes from gr_top + gr_offs while gr_offs < 0 (8 bytes each), otherwise from stack; a floating
// argument from vr_top + vr_offs while vr_offs < 0 (16 bytes each), otherwise from stack. Each conversion is handed to
// the host snprintf on its own with the argument fetched that way.

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

namespace {

struct aarch64_va {
    unsigned char *stack;
    unsigned char *gr_top;
    unsigned char *vr_top;
    std::int32_t gr_offs;
    std::int32_t vr_offs;
};

std::uint64_t next_int(aarch64_va &va) {
    std::uint64_t v = 0;
    if (va.gr_offs < 0) {
        std::memcpy(&v, va.gr_top + va.gr_offs, 8);
        va.gr_offs += 8;
    } else {
        std::memcpy(&v, va.stack, 8);
        va.stack += 8;
    }
    return v;
}

double next_double(aarch64_va &va) {
    double d = 0;
    if (va.vr_offs < 0) {
        std::memcpy(&d, va.vr_top + va.vr_offs, 8);
        va.vr_offs += 16;
    } else {
        std::memcpy(&d, va.stack, 8);
        va.stack += 8;
    }
    return d;
}

std::string format_va(const char *fmt, aarch64_va va) {
    std::string out;
    char buf[1024];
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
        std::string spec = "%";
        const char *q = p + 1;
        int star_width = 0, star_prec = 0;
        bool has_star_w = false, has_star_p = false, in_prec = false;
        while (*q != '\0' && std::strchr("-+ #0123456789.*", *q) != nullptr) {
            if (*q == '.') in_prec = true;
            if (*q == '*') {
                if (in_prec) { has_star_p = true; star_prec = static_cast<int>(next_int(va)); }
                else { has_star_w = true; star_width = static_cast<int>(next_int(va)); }
            }
            spec.push_back(*q++);
        }
        std::string len;
        while (*q != '\0' && std::strchr("hljztL", *q) != nullptr) len.push_back(*q++);
        if (*q == '\0') break;
        const char conv = *q;
        p = q;
        int n = 0;
        switch (conv) {
        case 'd': case 'i': {
            std::int64_t v = static_cast<std::int64_t>(next_int(va));
            if (len.empty() || len == "h" || len == "hh") v = static_cast<std::int32_t>(v);
            if (len == "h") v = static_cast<std::int16_t>(v);
            if (len == "hh") v = static_cast<std::int8_t>(v);
            std::string s = spec + "lld";
            n = has_star_w && has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, star_prec, static_cast<long long>(v))
                : has_star_w ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, static_cast<long long>(v))
                : has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_prec, static_cast<long long>(v))
                : std::snprintf(buf, sizeof buf, s.c_str(), static_cast<long long>(v));
            break;
        }
        case 'u': case 'x': case 'X': case 'o': case 'c': case 'p': {
            std::uint64_t v = next_int(va);
            if (conv != 'p' && (len.empty() || len == "h" || len == "hh")) v = static_cast<std::uint32_t>(v);
            if (len == "h") v = static_cast<std::uint16_t>(v);
            if (len == "hh") v = static_cast<std::uint8_t>(v);
            std::string s = spec + (conv == 'c' ? "c" : conv == 'p' ? "p" : std::string("ll") + conv);
            if (conv == 'c') {
                n = has_star_w ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, static_cast<int>(v))
                               : std::snprintf(buf, sizeof buf, s.c_str(), static_cast<int>(v));
            } else if (conv == 'p') {
                n = std::snprintf(buf, sizeof buf, "%p", reinterpret_cast<void *>(v));
            } else {
                n = has_star_w && has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, star_prec, static_cast<unsigned long long>(v))
                    : has_star_w ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, static_cast<unsigned long long>(v))
                    : has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_prec, static_cast<unsigned long long>(v))
                    : std::snprintf(buf, sizeof buf, s.c_str(), static_cast<unsigned long long>(v));
            }
            break;
        }
        case 's': {
            const char *str = reinterpret_cast<const char *>(next_int(va));
            if (str == nullptr) str = "(null)";
            std::string s = spec + "s";
            n = has_star_w && has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, star_prec, str)
                : has_star_w ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, str)
                : has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_prec, str)
                : std::snprintf(buf, sizeof buf, s.c_str(), str);
            break;
        }
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A': {
            double d = next_double(va);
            std::string s = spec + conv;
            n = has_star_w && has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, star_prec, d)
                : has_star_w ? std::snprintf(buf, sizeof buf, s.c_str(), star_width, d)
                : has_star_p ? std::snprintf(buf, sizeof buf, s.c_str(), star_prec, d)
                : std::snprintf(buf, sizeof buf, s.c_str(), d);
            break;
        }
        case 'n':
            next_int(va);
            break;
        default:
            out += spec + len + conv;
            break;
        }
        if (n > 0) out.append(buf, static_cast<std::size_t>(n) < sizeof buf ? static_cast<std::size_t>(n) : sizeof buf - 1);
    }
    return out;
}

}  // namespace

// Writes at most `cap` bytes including the terminator (cap 0: unbounded); returns the full formatted length.
extern "C" std::uint64_t lift_vsnprintf_va(char *buf, std::uint64_t cap, const char *fmt, const void *ap) {
    aarch64_va va;
    std::memcpy(&va, ap, sizeof va);
    const std::string s = format_va(fmt, va);
    if (buf != nullptr) {
        std::size_t n = s.size();
        if (cap != 0 && n >= cap) n = cap - 1;
        std::memcpy(buf, s.data(), n);
        buf[n] = '\0';
    }
    return s.size();
}
