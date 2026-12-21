#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <execinfo.h>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

int lift_format_regs(char *out, std::size_t cap, const char *fmt, const std::uint64_t *xs, int nx, const double *ds,
                     int nd);

// Hand ports of FLabel::setStringFunc, FLabel::init, and the printf-style FLabel entry points:
//   FLabel::setStringFunc(char const*)                                                            ELF 0x3aaf84
//   FLabel::setCalcScale(), FLabel::setScaleFunc(float, float, bool)                           ELF 0x3ab2b4, 0x3ab988
//   FLabel::FLabel(Node*, float, float, uint, int, bool, bool, FONT_TYPE, char const*, ...)        ELF 0x3aa710
//   FLabel::FLabel(Node*, float, float, uint, int, bool, bool, char const*, ...)                   ELF 0x3aaa30
//   FLabel::FLabel(Node*, float, float, uint, int, int, bool, bool, FONT_TYPE, char const*, ...)   ELF 0x3aabc0
//   FLabel::FLabel(Node*, float, float, uint, int, int, bool, bool, char const*, ...)              ELF 0x3aad4c
//   FLabel::setString(FONT_TYPE, char const*, ...)                                                 ELF 0x3ab630
//   FLabel::setString(char const*, ...)                                                            ELF 0x3ab770
//   FLabel::init(Node*, float, float, uint, float, float, bool, bool, FONT_TYPE, char const*)      ELF 0x3aa898
//   FLabel::FLabel()                                                                               ELF 0x3aa694
// The variadic bodies need the host va_list, Ghidra scrambles init's parameter order (floats first), and
// setStringFunc's decompile reuses one register for a float and a pointer (setCalcScale/setScaleFunc divide a
// NEON int->float lane pair that the lifter cannot express), so the generated bodies
// (analysis/flabel_decomp) are excluded. Each ctor vsnprintfs into a 1 KiB buffer and calls init.
//
// setStringFunc parses the text with Utf8Helper::getUtf8Ch and creates one FontCharManager::CHAR_DATA per glyph.
// A 0x0b byte starts an inline tag: "co" + 6 hex digits sets the colour, "he"/"wi" + 2 decimal digits set the
// height/width scale for the following glyphs. U+30FB (katakana middle dot) is drawn as '.'.
//
// FLabel layout (0x90 bytes):
//   +0x00 vector<CHAR_DATA*>  +0x18 std::string text        +0x30 Node* parent   +0x38 uint draw order
//   +0x3c/+0x40 float size w/h  +0x48/+0x4c float scale (1,1)  +0x50/+0x54 float calc scale
//   +0x58/+0x5c float pos       +0x60 u64 0                  +0x68 Vec2 anchor (ANCHOR_TOP_LEFT)
//   +0x70 u32 color (DAT_009e52a8 default)  +0x74 u32 shadow colour  +0x78 u32 edge colour
//   +0x7c u16 alpha 0xff        +0x80 int font type          +0x84 bool visible(1) +0x85 unuse-flag 1
//   +0x86/+0x87 bool shadow/edge  +0x88 u8 draw type 3       +0x8a/+0x8c i16 font base w/h (1,1)  +0x8e u16 0

#define PTR_ANCHOR_TOP_LEFT_00bc52e0 LIFT_DATA_AT(0xac52e0)
#define DAT_009e52a8 LIFT_DATA_AT(0x8e52a8)

namespace {

constexpr unsigned long kSetStringFunc = 0x3aaf84UL;
constexpr unsigned long kSetPositionFunc = 0x3abab4UL;
constexpr unsigned long kGetFontBaseW = 0x3cdebcUL;
constexpr unsigned long kGetFontBaseH = 0x3cdee0UL;
constexpr unsigned long kFontCharManagerGetInstance = 0x3cd924UL;
constexpr unsigned long kCreateFontChar = 0x3cdb10UL;
constexpr unsigned long kDeleteData = 0x3cdd20UL;
constexpr unsigned long kCharDataSetSize = 0x3cc904UL;
constexpr unsigned long kGetUtf8Ch = 0x3f9090UL;

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

float font_base(unsigned long vaddr, int fontType) {
    return reinterpret_cast<float (*)(int)>(lift_resolve(vaddr))(fontType);
}

// FLabel::FLabel(): the field defaults every constructor writes before init (the generated body (0x4aa694) builds
// the 1.0f scale pair from a NEON fmov lane the lifter does not type).
void flabel_defaults(void *self) {
    std::memset(self, 0, 0x90);
    put(self, 0x48, 1.0f);
    put(self, 0x4c, 1.0f);
    put(self, 0x50, 1.0f);
    put(self, 0x54, 1.0f);
    put<std::uint64_t>(self, 0x68, lift_load(reinterpret_cast<void *>(lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8)), 0, 8));
    put<std::uint64_t>(self, 0x70, lift_load(&DAT_009e52a8, 0, 8));
    put<std::uint16_t>(self, 0x7c, 0xff);
    put<std::uint64_t>(self, 0x80, 0x100000000ULL);
    put<std::uint8_t>(self, 0x88, 3);
    put<std::uint32_t>(self, 0x8a, 0x10001);
}

void flabel_init(void *self, void *node, float x, float y, unsigned order, float size, float sizeH, bool shadow,
                 bool edge, int fontType, const char *text) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_FLABEL") != nullptr;
    if (trace)
        std::fprintf(stderr, "[flabel] init %p at (%.1f, %.1f) size %.1f/%.1f type %d shadow %d edge %d from %p: \"%.40s\"\n", self, x, y,
                     size, sizeH, fontType, shadow, edge, __builtin_return_address(0), text ? text : "");
    put(self, 0x80, fontType);
    put(self, 0x38, order);
    put(self, 0x30, node);
    put<std::int16_t>(self, 0x8a, static_cast<std::int16_t>(font_base(kGetFontBaseW, fontType)));
    float baseH = font_base(kGetFontBaseH, fontType);
    put(self, 0x58, x);
    put(self, 0x5c, y);
    put<std::uint8_t>(self, 0x86, shadow);
    put<std::uint8_t>(self, 0x87, edge);
    put<std::int16_t>(self, 0x8c, static_cast<std::int16_t>(baseH));
    put(self, 0x48, 1.0f);
    put(self, 0x4c, 1.0f);
    put(self, 0x3c, size);
    put(self, 0x40, sizeH != 0.0f ? sizeH : size);
    put<std::uint8_t>(self, 0x85, 1);
    lift_fcall(kSetStringFunc, self, text);
    put(self, 0x50, get<float>(self, 0x3c) / static_cast<float>(get<std::int16_t>(self, 0x8a)));
    put(self, 0x54, get<float>(self, 0x40) / static_cast<float>(get<std::int16_t>(self, 0x8c)));
}

// The vector<CHAR_DATA*> at +0 in the host libc++ layout {begin, end, cap}.
void **chars_begin(void *self) { return get<void **>(self, 0x0); }
void **chars_end(void *self) { return get<void **>(self, 0x8); }
unsigned long chars_size(void *self) { return static_cast<unsigned long>(chars_end(self) - chars_begin(self)); }

void chars_push_null(void *self) {
    void *null = nullptr;
    lift_vector_push_back<void *>(self, &null);
}

int parse_two_digits(const char *p) {
    return (static_cast<unsigned char>(p[0]) - '0') * 10 + (static_cast<unsigned char>(p[1]) - '0');
}

void flabel_set_string_func(void *self, const char *text) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_FLABEL") != nullptr;
    if (trace)
    {
        std::fprintf(stderr, "[flabel] setString %p from %p: \"%.60s\"\n", self, __builtin_return_address(0),
                     text ? text : "");
        if (std::getenv("VALKYRIE_TRACE_FLABEL_BT")) {
            void *bt[12];
            const int n = backtrace(bt, 12);
            backtrace_symbols_fd(bt, n, 2);
        }
    }
    const char *p = text;
    lift_string_assign(reinterpret_cast<lift_string *>(static_cast<unsigned char *>(self) + 0x18), text,
                       std::strlen(text));
    float widthScale = 1.0f;
    float heightScale = 1.0f;
    unsigned long count = 0;
    auto get_ch = reinterpret_cast<int (*)(const char **)>(lift_resolve(kGetUtf8Ch));
    void *manager = reinterpret_cast<void *>(lift_fcall(kFontCharManagerGetInstance));
    for (;;) {
        int ch = get_ch(&p);
        while (ch == 0x0b) {
            if (p[0] != '\0' && p[1] != '\0') {
                if (p[0] == 'c' && p[1] == 'o') {
                    char hex[7] = {};
                    std::memcpy(hex, p + 2, 6);
                    put<std::uint32_t>(self, 0x70, static_cast<std::uint32_t>(std::strtoul(hex, nullptr, 16)) & 0xffffff);
                    p += 8;
                } else if (p[0] == 'h' && p[1] == 'e') {
                    heightScale = static_cast<float>(parse_two_digits(p + 2));
                    p += 4;
                } else if (p[0] == 'w' && p[1] == 'i') {
                    widthScale = static_cast<float>(parse_two_digits(p + 2));
                    p += 4;
                }
            }
            ch = get_ch(&p);
        }
        if (ch == 0) {
            break;
        }
        if (ch == 0x30fb) {
            ch = '.';
        }
        if (count == chars_size(self)) {
            chars_push_null(self);
        }
        void *existing = chars_begin(self)[count];
        // FontCharManager::createFontChar(CHAR_DATA*, uint code, FONT_TYPE, Node*, int order, float, float, int opacity,
        // uint colour, bool shadow, uint shadowColour, bool edge, uint edgeColour, Vec2 const& anchor, bool visible);
        // the host port (font_char_manager_create_port.cpp) takes the manager first.
        void *created = reinterpret_cast<void *>(lift_fcall(
            kCreateFontChar, manager, existing, static_cast<std::uint32_t>(ch), get<std::uint32_t>(self, 0x80),
            get<void *>(self, 0x30), get<int>(self, 0x38), widthScale, heightScale,
            static_cast<int>(get<std::int16_t>(self, 0x7c)), get<std::uint32_t>(self, 0x70),
            static_cast<bool>(get<std::uint8_t>(self, 0x86)), get<std::uint32_t>(self, 0x74),
            static_cast<bool>(get<std::uint8_t>(self, 0x87)), get<std::uint32_t>(self, 0x78),
            static_cast<const void *>(static_cast<unsigned char *>(self) + 0x68),
            static_cast<bool>(get<std::uint8_t>(self, 0x85))));
        chars_begin(self)[count] = created;
        ++count;
    }

    unsigned long size = chars_size(self);
    for (unsigned long i = count; i < size; ++i) {
        lift_fcall(kDeleteData, manager, chars_begin(self)[i]);
        chars_begin(self)[i] = nullptr;
    }
    if (count < size) {
        put(self, 0x8, chars_begin(self) + count);
    } else {
        for (unsigned long i = size; i < count; ++i) {
            chars_push_null(self);
        }
    }

    float sizeW = get<float>(self, 0x3c);
    float sizeH = get<float>(self, 0x40);
    float scaleX = get<float>(self, 0x48);
    float scaleY = get<float>(self, 0x4c);
    for (unsigned long i = 0, n = chars_size(self); i < n; ++i) {
        void *glyph = chars_begin(self)[i];
        if (glyph != nullptr) {
            lift_fcall(kCharDataSetSize, glyph, scaleX * sizeW, scaleY * sizeH);
        }
    }
    put(self, 0x50, sizeW / static_cast<float>(get<std::int16_t>(self, 0x8a)));
    put(self, 0x54, sizeH / static_cast<float>(get<std::int16_t>(self, 0x8c)));
    lift_fcall(kSetPositionFunc, self, get<float>(self, 0x58), get<float>(self, 0x5c), true);
}

void flabel_calc_scale(void *self) {
    put(self, 0x50, get<float>(self, 0x3c) / static_cast<float>(get<std::int16_t>(self, 0x8a)));
    put(self, 0x54, get<float>(self, 0x40) / static_cast<float>(get<std::int16_t>(self, 0x8c)));
}

void flabel_set_scale_func(void *self, float scaleX, float scaleY, bool force) {
    if (!force && get<float>(self, 0x48) == scaleX && get<float>(self, 0x4c) == scaleY) {
        return;
    }
    put(self, 0x48, scaleX);
    put(self, 0x4c, scaleY);
    float sizeW = get<float>(self, 0x3c);
    float sizeH = get<float>(self, 0x40);
    for (unsigned long i = 0, n = chars_size(self); i < n; ++i) {
        void *glyph = chars_begin(self)[i];
        if (glyph != nullptr) {
            lift_fcall(kCharDataSetSize, glyph, scaleX * sizeW, scaleY * sizeH);
        }
    }
    flabel_calc_scale(self);
    lift_fcall(kSetPositionFunc, self, get<float>(self, 0x58), get<float>(self, 0x5c), true);
}

// The libc++ std::string at +0x18: short form keeps the size in byte 0 (<< 1) and the text at +1.
const char *flabel_text(const void *self) {
    const auto *s = static_cast<const unsigned char *>(self) + 0x18;
    return (s[0] & 1) ? get<const char *>(s, 0x10) : reinterpret_cast<const char *>(s + 1);
}

bool flabel_text_equals(const void *self, const char *buf) {
    return std::strcmp(flabel_text(self), buf) == 0;
}

void flabel_ctor_ft(void *self, void *node, float x, float y, unsigned order, int size, bool shadow, bool edge,
                    int fontType, const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    flabel_defaults(self);
    flabel_init(self, node, x, y, order, static_cast<float>(size), 0.0f, shadow, edge, fontType, buf);
}

void flabel_ctor(void *self, void *node, float x, float y, unsigned order, int size, bool shadow, bool edge,
                 const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    flabel_defaults(self);
    flabel_init(self, node, x, y, order, static_cast<float>(size), 0.0f, shadow, edge, 0, buf);
}

void flabel_ctor_wh_ft(void *self, void *node, float x, float y, unsigned order, int sizeW, int sizeH, bool shadow,
                       bool edge, int fontType, const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    flabel_defaults(self);
    flabel_init(self, node, x, y, order, static_cast<float>(sizeW), static_cast<float>(sizeH), shadow, edge, fontType,
                buf);
}

void flabel_ctor_wh(void *self, void *node, float x, float y, unsigned order, int sizeW, int sizeH, bool shadow,
                    bool edge, const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (std::getenv("VALKYRIE_TRACE_FLABEL") != nullptr)
        std::fprintf(stderr, "[flabel] ctor_wh %p x=%.1f y=%.1f w=%d h=%d from %p\n", self, x, y, sizeW, sizeH, __builtin_return_address(0));
    flabel_defaults(self);
    flabel_init(self, node, x, y, order, static_cast<float>(sizeW), static_cast<float>(sizeH), shadow, edge, 0, buf);
}

void flabel_set_string_ft(void *self, int fontType, const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (get<int>(self, 0x80) == fontType && flabel_text_equals(self, buf)) {
        return;
    }
    put(self, 0x80, fontType);
    lift_fcall(kSetStringFunc, self, buf);
}

void flabel_set_string(void *self, const char *fmt, ...) {
    char buf[1024] = {};
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (flabel_text_equals(self, buf)) {
        return;
    }
    lift_fcall(kSetStringFunc, self, buf);
}

lift_fn_register lift_reg_flabel_set_string_func(0x3aaf84UL, reinterpret_cast<void *>(&flabel_set_string_func));
lift_fn_register lift_reg_flabel_calc_scale(0x3ab2b4UL, reinterpret_cast<void *>(&flabel_calc_scale));
lift_fn_register lift_reg_flabel_set_scale_func(0x3ab988UL, reinterpret_cast<void *>(&flabel_set_scale_func));
lift_fn_register lift_reg_flabel_default_ctor(0x3aa694UL, reinterpret_cast<void *>(&flabel_defaults));
lift_fn_register lift_reg_flabel_init(0x3aa898UL, reinterpret_cast<void *>(&flabel_init));
// Function-table entries for the variadic constructors and setString. Callers through the table (asm2c
// translations, lift_fcall) pass arguments the Android (AAPCS64) way: the format arguments continue in the free x / d
// registers and then in 8-byte stack slots, which the caller's emulated stack holds (lift_sp_pass). The C-variadic
// functions above read them from the host stack (Apple arm64) and stay for generated callers that call by name.
struct RegArgs {
    std::uint64_t x[8];
    double d[8];
    std::uint64_t stack[16];
};

RegArgs reg_args(std::uint64_t a0, std::uint64_t a1, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4,
                 std::uint64_t a5, std::uint64_t a6, std::uint64_t a7, double d0, double d1, double d2, double d3,
                 double d4, double d5, double d6, double d7) {
    RegArgs r{{a0, a1, a2, a3, a4, a5, a6, a7}, {d0, d1, d2, d3, d4, d5, d6, d7}, {}};
    if (const std::uint64_t sp = lift_sp_pass) {
        std::memcpy(r.stack, reinterpret_cast<const void *>(sp), sizeof r.stack);
        lift_sp_pass = 0;
    }
    return r;
}

// Formats with the format string in integer argument `fmtIndex` (x register or, from 8, stack slot) and the format
// arguments after it; float format arguments start at d[firstD].
void reg_format(const RegArgs &r, int fmtIndex, int firstD, char *buf, std::size_t cap) {
    std::uint64_t ints[24];
    int n = 0;
    for (int i = 0; i < 8; ++i) ints[n++] = r.x[i];
    for (int i = 0; i < 16; ++i) ints[n++] = r.stack[i];
    const char *fmt = reinterpret_cast<const char *>(ints[fmtIndex]);
    lift_format_regs(buf, cap, fmt, ints + fmtIndex + 1, n - fmtIndex - 1, r.d + firstD, 8 - firstD);
}

#define FLABEL_REG_PARAMS                                                                                        \
    std::uint64_t a0, std::uint64_t a1, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4, std::uint64_t a5, \
        std::uint64_t a6, std::uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5,   \
        double d6, double d7
#define FLABEL_REG_ARGS a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7

float reg_float(double d) {
    float f;
    std::uint32_t bits = static_cast<std::uint32_t>(*reinterpret_cast<const std::uint64_t *>(&d));
    std::memcpy(&f, &bits, sizeof f);
    return f;
}

// FLabel(Node*, float x, float y, unsigned order, int size, bool shadow, bool edge, int fontType, const char*, ...)
void flabel_ctor_ft_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 7, 2, buf, sizeof buf);
    void *self = reinterpret_cast<void *>(a0);
    flabel_defaults(self);
    flabel_init(self, reinterpret_cast<void *>(a1), reg_float(d0), reg_float(d1), static_cast<unsigned>(a2),
                static_cast<float>(static_cast<int>(a3)), 0.0f, (a4 & 1) != 0, (a5 & 1) != 0, static_cast<int>(a6), buf);
}

// FLabel(Node*, float x, float y, unsigned order, int size, bool shadow, bool edge, const char*, ...)
void flabel_ctor_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 6, 2, buf, sizeof buf);
    void *self = reinterpret_cast<void *>(a0);
    flabel_defaults(self);
    flabel_init(self, reinterpret_cast<void *>(a1), reg_float(d0), reg_float(d1), static_cast<unsigned>(a2),
                static_cast<float>(static_cast<int>(a3)), 0.0f, (a4 & 1) != 0, (a5 & 1) != 0, 0, buf);
}

// FLabel(Node*, float x, float y, unsigned order, int w, int h, bool shadow, bool edge, int fontType, const char*, ...)
void flabel_ctor_wh_ft_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 8, 2, buf, sizeof buf);
    void *self = reinterpret_cast<void *>(a0);
    flabel_defaults(self);
    flabel_init(self, reinterpret_cast<void *>(a1), reg_float(d0), reg_float(d1), static_cast<unsigned>(a2),
                static_cast<float>(static_cast<int>(a3)), static_cast<float>(static_cast<int>(a4)), (a5 & 1) != 0,
                (a6 & 1) != 0, static_cast<int>(a7), buf);
}

// FLabel(Node*, float x, float y, unsigned order, int w, int h, bool shadow, bool edge, const char*, ...)
void flabel_ctor_wh_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 7, 2, buf, sizeof buf);
    void *self = reinterpret_cast<void *>(a0);
    flabel_defaults(self);
    flabel_init(self, reinterpret_cast<void *>(a1), reg_float(d0), reg_float(d1), static_cast<unsigned>(a2),
                static_cast<float>(static_cast<int>(a3)), static_cast<float>(static_cast<int>(a4)), (a5 & 1) != 0,
                (a6 & 1) != 0, 0, buf);
}

// FLabel::setString(int fontType, const char*, ...)
void flabel_set_string_ft_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 2, 0, buf, sizeof buf);
    flabel_set_string_ft(reinterpret_cast<void *>(a0), static_cast<int>(a1), "%s", buf);
}

// FLabel::setString(const char*, ...)
void flabel_set_string_regs(FLABEL_REG_PARAMS) {
    const RegArgs r = reg_args(FLABEL_REG_ARGS);
    char buf[1024] = {};
    reg_format(r, 1, 0, buf, sizeof buf);
    flabel_set_string(reinterpret_cast<void *>(a0), "%s", buf);
}

lift_fn_register lift_reg_flabel_ctor_ft(0x3aa710UL, reinterpret_cast<void *>(&flabel_ctor_ft_regs));
lift_fn_register lift_reg_flabel_ctor(0x3aaa30UL, reinterpret_cast<void *>(&flabel_ctor_regs));
lift_fn_register lift_reg_flabel_ctor_wh_ft(0x3aabc0UL, reinterpret_cast<void *>(&flabel_ctor_wh_ft_regs));
lift_fn_register lift_reg_flabel_ctor_wh(0x3aad4cUL, reinterpret_cast<void *>(&flabel_ctor_wh_regs));
lift_fn_register lift_reg_flabel_set_string_ft(0x3ab630UL, reinterpret_cast<void *>(&flabel_set_string_ft_regs));
lift_fn_register lift_reg_flabel_set_string(0x3ab770UL, reinterpret_cast<void *>(&flabel_set_string_regs));

}  // namespace
