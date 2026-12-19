#include <cstdint>
#include <cstdio>
#include <cstring>

// printf-style formatting for game functions reached through the function table with the arm64 Android
// (AAPCS64) variadic convention: integer and pointer arguments arrive in the next free x registers and
// floating-point ones in the next free d registers. The host's C-variadic functions cannot be used from those
// callers on Apple arm64, where variadic arguments are passed on the stack.
//
// Formats `fmt` into `out`, taking each conversion's argument from `xs` (integers, pointers, strings) or `ds`
// (%f %e %g %a) in order. Returns the number of characters written, as snprintf does.
int lift_format_regs(char *out, std::size_t cap, const char *fmt, const std::uint64_t *xs, int nx,
                     const double *ds, int nd) {
    std::size_t len = 0;
    int xi = 0, di = 0;
    auto put = [&](const char *s, std::size_t n) {
        if (len < cap) {
            std::size_t room = cap - len - 1;
            std::memcpy(out + len, s, n < room ? n : room);
        }
        len += n;
    };
    for (const char *p = fmt ? fmt : ""; *p != '\0';) {
        if (*p != '%') {
            const char *q = std::strchr(p, '%');
            std::size_t n = q ? static_cast<std::size_t>(q - p) : std::strlen(p);
            put(p, n);
            p += n;
            continue;
        }
        if (p[1] == '%') {
            put("%", 1);
            p += 2;
            continue;
        }
        // %[flags][width][.precision][length]conversion; '*' widths are not used by the game.
        const char *start = p++;
        while (*p != '\0' && std::strchr("-+ #0'", *p)) ++p;
        while (*p >= '0' && *p <= '9') ++p;
        if (*p == '.') {
            ++p;
            while (*p >= '0' && *p <= '9') ++p;
        }
        while (*p != '\0' && std::strchr("hljztL", *p)) ++p;
        if (*p == '\0') break;
        const char conv = *p++;
        char spec[32];
        std::size_t sl = static_cast<std::size_t>(p - start);
        if (sl >= sizeof spec) sl = sizeof spec - 1;
        std::memcpy(spec, start, sl);
        spec[sl] = '\0';
        char piece[1024];
        int n = 0;
        if (std::strchr("fFeEgGaA", conv)) {
            n = std::snprintf(piece, sizeof piece, spec, di < nd ? ds[di++] : 0.0);
        } else {
            const std::uint64_t v = xi < nx ? xs[xi++] : 0;
            if (conv == 's') n = std::snprintf(piece, sizeof piece, spec, v ? reinterpret_cast<const char *>(v) : "(null)");
            else if (conv == 'p') n = std::snprintf(piece, sizeof piece, spec, reinterpret_cast<void *>(v));
            else if (conv == 'c') n = std::snprintf(piece, sizeof piece, spec, static_cast<int>(v));
            else if (std::strstr(spec, "ll") || std::strchr(spec, 'j') || std::strchr(spec, 'z') ||
                     std::strchr(spec, 't') || std::strchr(spec, 'l'))
                n = std::snprintf(piece, sizeof piece, spec, static_cast<long long>(v));
            else if (std::strchr("di", conv)) n = std::snprintf(piece, sizeof piece, spec, static_cast<int>(v));
            else n = std::snprintf(piece, sizeof piece, spec, static_cast<unsigned>(v));
        }
        if (n > 0) put(piece, static_cast<std::size_t>(n) < sizeof piece ? static_cast<std::size_t>(n) : sizeof piece - 1);
    }
    if (cap > 0) out[len < cap ? len : cap - 1] = '\0';
    return static_cast<int>(len);
}
