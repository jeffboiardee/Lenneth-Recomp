// Hand port of the libpng scalar math helpers that Ghidra could not lift: png_muldiv, png_reciprocal,
// png_reciprocal2, and the 8/16-bit gamma correctors. Ghidra read their double constants through integer
// loads, so the constants below are the values stored in the binary's rodata (255.0, 65535.0, 1e-5, 1e10,
// 1e15, and the int32 limits). Each function is bound to its original C symbol name.

#include <cmath>
#include <cstdint>

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

namespace {

constexpr double kInt32Max = 2147483647.0;
constexpr double kInt32Min = -2147483648.0;
constexpr double kReciprocalNumerator = 10000000000.0;
constexpr double kReciprocal2Numerator = 1000000000000000.0;
constexpr double kGamma8Max = 255.0;
constexpr double kGamma16Max = 65535.0;
constexpr double kGammaScale = 1e-5;

// Truncates q toward zero like (double)(long)q, then accepts it only inside the int32 range.
// Values outside the long range are rejected before the cast, so the cast stays defined.
bool to_int32_checked(double q, int *out) {
    if (!(q > -9.0e18 && q < 9.0e18)) return false;
    double t = static_cast<double>(static_cast<long>(q));
    if (t > kInt32Max || t < kInt32Min) return false;
    *out = static_cast<int>(t);
    return true;
}

long muldiv(int *out, int a, int b, int c) {
    if (c == 0) return 0;
    if (a == 0 || b == 0) {
        *out = 0;
        return 1;
    }
    int r = 0;
    if (!to_int32_checked((static_cast<double>(a) * static_cast<double>(b)) / static_cast<double>(c) + 0.5, &r)) {
        return 0;
    }
    *out = r;
    return 1;
}

int reciprocal(int i) {
    int r = 0;
    if (!to_int32_checked(kReciprocalNumerator / static_cast<double>(i) + 0.5, &r)) return 0;
    return r;
}

int reciprocal2(int a, int b) {
    int r = 0;
    if (!to_int32_checked((kReciprocal2Numerator / static_cast<double>(a)) / static_cast<double>(b) + 0.5, &r)) {
        return 0;
    }
    return r;
}

long gamma_8bit(int v, int gamma) {
    if (static_cast<unsigned>(v) - 1U < 0xFEU) {
        double f = std::pow(static_cast<double>(v) / kGamma8Max, static_cast<double>(gamma) * kGammaScale);
        return static_cast<long>(static_cast<unsigned char>(static_cast<int>(kGamma8Max * f + 0.5)));
    }
    return static_cast<long>(static_cast<unsigned char>(v));
}

long gamma_16bit(int v, int gamma) {
    if (static_cast<unsigned>(v) - 1U < 0xFFFEU) {
        double f = std::pow(static_cast<double>(v) / kGamma16Max, static_cast<double>(gamma) * kGammaScale);
        return static_cast<long>(static_cast<unsigned short>(static_cast<int>(kGamma16Max * f + 0.5)));
    }
    return static_cast<long>(static_cast<unsigned short>(v));
}

}  // namespace

extern "C" long lift_c_png_muldiv(int *out, int a, int b, int c) LIFT_C_LABEL("png_muldiv");
extern "C" long lift_c_png_muldiv(int *out, int a, int b, int c) { return muldiv(out, a, b, c); }

extern "C" int lift_c_png_reciprocal(int i) LIFT_C_LABEL("png_reciprocal");
extern "C" int lift_c_png_reciprocal(int i) { return reciprocal(i); }

extern "C" int lift_c_png_reciprocal2(int a, int b) LIFT_C_LABEL("png_reciprocal2");
extern "C" int lift_c_png_reciprocal2(int a, int b) { return reciprocal2(a, b); }

extern "C" long lift_c_png_gamma_8bit_correct(int v, int gamma) LIFT_C_LABEL("png_gamma_8bit_correct");
extern "C" long lift_c_png_gamma_8bit_correct(int v, int gamma) { return gamma_8bit(v, gamma); }

extern "C" long lift_c_png_gamma_16bit_correct(int v, int gamma) LIFT_C_LABEL("png_gamma_16bit_correct");
extern "C" long lift_c_png_gamma_16bit_correct(int v, int gamma) { return gamma_16bit(v, gamma); }
