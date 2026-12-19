// Hand port of png_build_gamma_table and the 16-bit sub-table builder it calls (FUN_00954fc0 in the decompile).
// Ghidra's output for both is dominated by unrolled, vectorized copies of the same scalar loops, so the scalar
// semantics are written here. Offsets are into png_struct. The function is bound to its original C symbol name.

#include <cmath>
#include <cstddef>
#include <cstdint>

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" {
void *png_malloc_base(void *png, std::size_t n);
void *png_calloc(void *png, std::size_t n);
void png_destroy_gamma_table(void *png);
bool png_gamma_significant(int gamma);
void png_warning(void *png, const char *msg);
int png_reciprocal(int i);
int png_reciprocal2(int a, int b);
long png_gamma_8bit_correct(int v, int gamma);
long png_gamma_16bit_correct(int v, int gamma);
}

namespace {

// png_struct offsets.
constexpr std::uintptr_t kSigBitsFlag = 0x2af;
constexpr std::uintptr_t kSigBits320 = 0x320;
constexpr std::uintptr_t kSigBits321 = 0x321;
constexpr std::uintptr_t kSigBits322 = 0x322;
constexpr std::uintptr_t kSigBits323 = 0x323;
constexpr std::uintptr_t kFlags = 0x16c;
constexpr std::uintptr_t kShift = 0x2e8;
constexpr std::uintptr_t kScreenGamma = 0x2ec;
constexpr std::uintptr_t kFileGamma = 0x510;
constexpr std::uintptr_t kGamma8 = 0x2f0;
constexpr std::uintptr_t kSubTables = 0x2f8;
constexpr std::uintptr_t kGammaFrom8 = 0x300;
constexpr std::uintptr_t kGammaTo8 = 0x308;
constexpr std::uintptr_t kGammaFrom16 = 0x310;
constexpr std::uintptr_t kGammaTo16 = 0x318;

constexpr std::uint32_t kGammaRebuildMask = 0x600080;
constexpr std::uint32_t kWideGammaMask = 0x4000400;
constexpr int kDefaultGamma = 100000;
constexpr double kGammaScale = 1e-5;
constexpr double kGamma16Max = 65535.0;
constexpr double kIntMax = 2147483647.0;
constexpr double kIntMin = -2147483648.0;

template <typename T>
T &field(void *png, std::uintptr_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(png) + off);
}

// Builds the 16-bit sub-tables at *slot: 2^(8-shift) tables of 256 shorts, indexed by the output value.
void build_sub_tables(void *png, void **slot, int shift, int gamma) {
    const unsigned n = 8u - static_cast<unsigned>(shift);
    const unsigned count = 1u << n;
    const std::uint32_t maxv = (1u << (16 - shift)) - 1;
    auto **tables = static_cast<std::int16_t **>(png_calloc(png, count * sizeof(void *)));
    *slot = tables;
    const bool significant = png_gamma_significant(gamma);
    for (unsigned i = 0; i < count; ++i) {
        auto *sub = static_cast<std::int16_t *>(png_malloc_base(png, 0x200));
        tables[i] = sub;
        for (unsigned j = 0; j < 256; ++j) {
            const std::uint32_t index = (j << n) + i;
            if (significant) {
                double x = static_cast<double>(index) * (1.0 / static_cast<double>(static_cast<int>(maxv)));
                double v = kGamma16Max * std::pow(x, static_cast<double>(gamma) * kGammaScale) + 0.5;
                sub[j] = static_cast<std::int16_t>(static_cast<int>(v));
            } else if (shift != 0) {
                std::uint32_t num = (1u << (15 - shift)) + index * 0xffffu;
                sub[j] = maxv != 0 ? static_cast<std::int16_t>(num / maxv) : 0;
            } else {
                sub[j] = static_cast<std::int16_t>(j * 0x100 + i);
            }
        }
    }
}

// Mode B of the 16-bit path. This logic is inline in png_build_gamma_table's decompile, not in FUN_00954fc0.
// It fills the same sub-table layout by inverting the corrected 16-bit curve.
void build_sub_tables_inverted(void *png, int shift, int gamma) {
    const unsigned n = 8u - static_cast<unsigned>(shift);
    const unsigned count = 1u << n;
    const std::uint32_t total = count * 256u;
    auto **tables = static_cast<std::uint16_t **>(png_calloc(png, count * sizeof(void *)));
    field<void *>(png, kSubTables) = tables;
    for (unsigned i = 0; i < count; ++i) {
        tables[i] = static_cast<std::uint16_t *>(png_malloc_base(png, 0x200));
    }

    std::uint32_t out = 0;
    for (std::uint32_t v = 0; v != 0xffff; v += 0x101) {
        std::uint32_t c = static_cast<std::uint32_t>(png_gamma_16bit_correct(static_cast<int>(v + 0x80), gamma)) & 0xffff;
        std::uint32_t limit = (c * ((1u << (16 - shift)) - 1) + 0x8000) / 0xffff + 1;
        while (out < limit) {
            tables[out & (0xffu >> shift)][out >> n] = static_cast<std::uint16_t>(v);
            ++out;
        }
    }
    for (; out < total; ++out) {
        tables[out & (0xffu >> shift)][out >> n] = 0xffff;
    }
}

// Mirrors the decompile's shift and mode selection. Returns the shift and sets *wide when the 16-bit path uses
// the inverted sub-table build (mode B).
int select_shift(void *png, bool *wide) {
    const std::uint32_t flags = field<std::uint32_t>(png, kFlags);
    const std::uint32_t wide_bits = flags & kWideGammaMask;

    unsigned sig;
    if (((field<std::uint8_t>(png, kSigBitsFlag) >> 1) & 1) == 0) {
        sig = field<std::uint8_t>(png, kSigBits323);
    } else {
        unsigned a = field<std::uint8_t>(png, kSigBits320);
        if (a <= field<std::uint8_t>(png, kSigBits321)) a = field<std::uint8_t>(png, kSigBits321);
        sig = field<std::uint8_t>(png, kSigBits322);
        if (sig <= a) sig = a;
    }

    if (static_cast<std::uint8_t>(sig - 1) >= 0xf) {
        *wide = wide_bits != 0;
        return *wide ? 5 : 0;
    }
    const unsigned b = static_cast<std::uint8_t>(16u - sig);
    if (b < 5 && wide_bits != 0) {
        *wide = true;
        return 5;
    }
    *wide = wide_bits != 0;
    return b < 9 ? static_cast<int>(b) : 8;
}

void build_16bit(void *png) {
    bool wide = false;
    const int shift = select_shift(png, &wide);
    field<std::uint32_t>(png, kShift) = static_cast<std::uint32_t>(shift);
    const int screen = field<int>(png, kScreenGamma);
    const int file = field<int>(png, kFileGamma);

    if (!wide) {
        const int gamma = screen < 1 ? kDefaultGamma : png_reciprocal2(file, screen);
        build_sub_tables(png, &field<void *>(png, kSubTables), shift, gamma);
    } else {
        int gamma = kDefaultGamma;
        if (screen >= 1) {
            double scaled = static_cast<double>(screen) * static_cast<double>(file) * kGammaScale + 0.5;
            double t = static_cast<double>(static_cast<long>(scaled));
            gamma = (t > kIntMax || t < kIntMin) ? 0 : static_cast<int>(t);
        }
        build_sub_tables_inverted(png, shift, gamma);
    }

    if ((field<std::uint32_t>(png, kFlags) & kGammaRebuildMask) == 0) return;
    build_sub_tables(png, &field<void *>(png, kGammaTo16), shift, png_reciprocal(file));
    build_sub_tables(png, &field<void *>(png, kGammaFrom16), shift,
                     screen < 1 ? file : png_reciprocal(screen));
}

// Allocates a 256-entry 8-bit table at the given png_struct slot, filled with the corrected curve when gamma is
// significant and with the identity otherwise.
void build_8bit_table(void *png, std::uintptr_t slot, int gamma) {
    auto *table = static_cast<std::uint8_t *>(png_malloc_base(png, 0x100));
    field<void *>(png, slot) = table;
    if (png_gamma_significant(gamma)) {
        for (unsigned i = 0; i < 256; ++i) {
            table[i] = static_cast<std::uint8_t>(png_gamma_8bit_correct(static_cast<int>(i), gamma));
        }
    } else {
        for (unsigned i = 0; i < 256; ++i) table[i] = static_cast<std::uint8_t>(i);
    }
}

void build_8bit(void *png) {
    const int screen = field<int>(png, kScreenGamma);
    const int file = field<int>(png, kFileGamma);
    const int gamma = screen < 1 ? kDefaultGamma : png_reciprocal2(file, screen);
    build_8bit_table(png, kGamma8, gamma);

    if ((field<std::uint32_t>(png, kFlags) & kGammaRebuildMask) == 0) return;
    build_8bit_table(png, kGammaTo8, png_reciprocal(file));
    build_8bit_table(png, kGammaFrom8, screen < 1 ? file : png_reciprocal(screen));
}

}  // namespace

extern "C" void png_build_gamma_table(void *png, int bit_depth) LIFT_C_LABEL("png_build_gamma_table");
extern "C" void png_build_gamma_table(void *png, int bit_depth) {
    if (field<void *>(png, kGamma8) != nullptr || field<void *>(png, kSubTables) != nullptr) {
        png_warning(png, "gamma table being rebuilt");
        png_destroy_gamma_table(png);
    }
    if (bit_depth > 8) {
        build_16bit(png);
    } else {
        build_8bit(png);
    }
}
