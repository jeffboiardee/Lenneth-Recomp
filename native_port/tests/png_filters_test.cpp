// Hand-computed PNG unfilter vectors for the libpng filter labels in lift/png_filters.cpp.
// Each expected row was worked out from the PNG specification formulas, not by running the code under test.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" void lift_test_sub(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966610");
extern "C" void lift_test_up(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966a98");
extern "C" void lift_test_avg(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966f04");
extern "C" void lift_test_paeth1(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_009679ac");
extern "C" void lift_test_paethN(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00967a40");

namespace {

int failures = 0;

// png_row_info layout: rowbytes at +0x8 (size_t), pixel_depth at +0x13 (byte).
void make_info(unsigned char *ri, size_t rowbytes, unsigned bpp) {
    std::memset(ri, 0, 0x20);
    std::memcpy(ri + 0x8, &rowbytes, sizeof rowbytes);
    ri[0x13] = static_cast<unsigned char>(bpp * 8);
}

template <size_t N>
void check_row(const char *name, void (*fn)(void *, uint8_t *, const uint8_t *), size_t rowbytes, unsigned bpp,
               const uint8_t (&raw)[N], const uint8_t *prev, const uint8_t (&expected)[N]) {
    unsigned char ri[0x20];
    uint8_t row[N];
    make_info(ri, rowbytes, bpp);
    std::memcpy(row, raw, N);
    fn(ri, row, prev);
    if (std::memcmp(row, expected, N) != 0) {
        std::printf("FAIL %s bpp=%u:", name, bpp);
        for (size_t i = 0; i < N; ++i) std::printf(" %u", row[i]);
        std::printf(" (expected");
        for (size_t i = 0; i < N; ++i) std::printf(" %u", expected[i]);
        std::printf(")\n");
        ++failures;
    } else {
        std::printf("ok   %s bpp=%u\n", name, bpp);
    }
}

}  // namespace

int main() {
    const uint8_t prev4[4] = {5, 6, 7, 8};
    const uint8_t prev6[6] = {10, 20, 30, 40, 50, 60};

    // sub: row[i] += row[i - bpp] for i >= bpp.
    {
        const uint8_t raw[4] = {1, 1, 1, 1};
        const uint8_t exp[4] = {1, 2, 3, 4};
        check_row("sub", lift_test_sub, 4, 1, raw, prev4, exp);
    }
    {
        const uint8_t raw[6] = {10, 20, 30, 1, 1, 1};
        const uint8_t exp[6] = {10, 20, 30, 11, 21, 31};
        check_row("sub", lift_test_sub, 6, 3, raw, prev6, exp);
    }

    // up: row[i] += prev[i].
    {
        const uint8_t raw[4] = {1, 1, 1, 1};
        const uint8_t exp[4] = {6, 7, 8, 9};
        check_row("up", lift_test_up, 4, 1, raw, prev4, exp);
    }
    {
        const uint8_t raw[6] = {1, 1, 1, 1, 1, 1};
        const uint8_t exp[6] = {11, 21, 31, 41, 51, 61};
        check_row("up", lift_test_up, 6, 3, raw, prev6, exp);
    }

    // avg: first bpp bytes use prev >> 1; later bytes use (left + prev) >> 1.
    {
        const uint8_t prev[4] = {4, 4, 4, 4};
        const uint8_t raw[4] = {0, 0, 0, 0};
        const uint8_t exp[4] = {2, 3, 3, 3};
        check_row("avg", lift_test_avg, 4, 1, raw, prev, exp);
    }
    {
        const uint8_t prev[6] = {10, 20, 30, 40, 50, 60};
        const uint8_t raw[6] = {0, 0, 0, 0, 0, 0};
        // i0..2: prev>>1 = 5, 10, 15. i3: (5+40)>>1 = 22. i4: (10+50)>>1 = 30. i5: (15+60)>>1 = 37.
        const uint8_t exp[6] = {5, 10, 15, 22, 30, 37};
        check_row("avg", lift_test_avg, 6, 3, raw, prev, exp);
    }

    // paeth, bpp == 1 variant: the predictor picks b (up) on this row.
    {
        const uint8_t prev[4] = {10, 20, 30, 40};
        const uint8_t raw[4] = {1, 1, 1, 1};
        const uint8_t exp[4] = {11, 21, 31, 41};
        check_row("paeth", lift_test_paeth1, 4, 1, raw, prev, exp);
    }
    // paeth, bpp == 1: the predictor picks a (left) because p - a is zero.
    {
        const uint8_t prev[2] = {10, 10};
        const uint8_t raw[2] = {10, 0};
        const uint8_t exp[2] = {20, 20};
        check_row("paeth", lift_test_paeth1, 2, 1, raw, prev, exp);
    }
    // paeth, bpp > 1 variant.
    {
        const uint8_t raw[6] = {1, 1, 1, 1, 1, 1};
        const uint8_t exp[6] = {11, 21, 31, 41, 51, 61};
        check_row("paeth", lift_test_paethN, 6, 3, raw, prev6, exp);
    }
    {
        // Every byte is in the first bpp bytes, so each is raw + up: {10+10, 0+10}.
        const uint8_t prev[2] = {10, 10};
        const uint8_t raw[2] = {10, 0};
        const uint8_t exp[2] = {20, 10};
        check_row("paeth", lift_test_paethN, 2, 2, raw, prev, exp);
    }

    std::printf("%s (%d failures)\n", failures ? "FAILED" : "PASSED", failures);
    return failures ? 1 : 0;
}
