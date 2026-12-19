// Checks the hand-ported libpng math helpers against values computed by hand from the same formulas.

#include <cstdio>

// Same asm labels as lift/png_math.cpp, so the test links against the bound C symbols.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" long lift_c_png_muldiv(int *out, int a, int b, int c) LIFT_C_LABEL("png_muldiv");
extern "C" int lift_c_png_reciprocal(int i) LIFT_C_LABEL("png_reciprocal");
extern "C" int lift_c_png_reciprocal2(int a, int b) LIFT_C_LABEL("png_reciprocal2");
extern "C" long lift_c_png_gamma_8bit_correct(int v, int gamma) LIFT_C_LABEL("png_gamma_8bit_correct");
extern "C" long lift_c_png_gamma_16bit_correct(int v, int gamma) LIFT_C_LABEL("png_gamma_16bit_correct");

static int failures = 0;

static void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

int main() {
    int out = -1;
    check(lift_c_png_muldiv(&out, 3, 4, 2) == 1 && out == 6, "muldiv 3*4/2 = 6");
    out = -1;
    check(lift_c_png_muldiv(&out, 0, 5, 3) == 1 && out == 0, "muldiv zero operand writes 0");
    out = -1;
    check(lift_c_png_muldiv(&out, 3, 4, 0) == 0, "muldiv divide by zero fails");
    out = -1;
    check(lift_c_png_muldiv(&out, 1 << 30, 4, 1) == 0, "muldiv overflow fails");

    check(lift_c_png_reciprocal(1000000) == 10000, "reciprocal(1e6) = 1e4");
    check(lift_c_png_reciprocal(2) == 0, "reciprocal(2) overflows int32");
    check(lift_c_png_reciprocal(0) == 0, "reciprocal(0) is rejected");
    check(lift_c_png_reciprocal2(1000, 1000) == 1000000000, "reciprocal2(1000, 1000) = 1e9");
    check(lift_c_png_reciprocal2(1, 1) == 0, "reciprocal2(1, 1) overflows int32");

    check(lift_c_png_gamma_8bit_correct(0, 100000) == 0, "gamma8 0 passes through");
    check(lift_c_png_gamma_8bit_correct(255, 100000) == 255, "gamma8 255 passes through");
    check(lift_c_png_gamma_8bit_correct(128, 100000) == 128, "gamma8 identity at gamma 1.0");
    check(lift_c_png_gamma_8bit_correct(10, 0) == 255, "gamma8 exponent 0 maps to 255");
    check(lift_c_png_gamma_8bit_correct(100, 50000) == 160, "gamma8 exponent 0.5");

    check(lift_c_png_gamma_16bit_correct(65535, 100000) == 65535, "gamma16 max passes through");
    check(lift_c_png_gamma_16bit_correct(32768, 100000) == 32768, "gamma16 identity at gamma 1.0");
    check(lift_c_png_gamma_16bit_correct(10, 0) == 65535, "gamma16 exponent 0 maps to 65535");

    if (failures == 0) std::printf("png_math_test: all checks passed\n");
    return failures == 0 ? 0 : 1;
}
