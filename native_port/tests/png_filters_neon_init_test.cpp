// Checks the NEON filter-table init: up is always set, sub/avg/paeth follow bpp 3 or 4, and other bpp values leave the
// sub/avg/paeth entries alone.

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "native_port/lift/data_image.h"

#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" long lift_c_png_init_filter_functions_neon(long png) LIFT_C_LABEL("png_init_filter_functions_neon");

static unsigned char g_image[0x900000];
unsigned char *lift_data_base = g_image;

static int g_failures = 0;
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                        \
        }                                                                        \
    } while (0)

static void put_slot(std::uintptr_t vaddr, std::uint64_t value) {
    std::memcpy(g_image + (vaddr - LIFT_DATA_IMAGE_LO), &value, sizeof value);
}

static std::uint64_t at64(const unsigned char *png, std::uintptr_t off) {
    std::uint64_t v;
    std::memcpy(&v, png + off, sizeof v);
    return v;
}

int main() {
    put_slot(0xac1ae0, 0x87b010);  // up
    put_slot(0xac3ce0, 0x87b03c);  // sub3
    put_slot(0xac4778, 0x87b138);  // avg3
    put_slot(0xac03c0, 0x87b2a4);  // paeth3
    put_slot(0xac2308, 0x87b0ac);  // sub4
    put_slot(0xac0928, 0x87b1d8);  // avg4
    put_slot(0xac2958, 0x87b410);  // paeth4

    unsigned char png[0x600];

    std::memset(png, 0, sizeof png);
    png[0x2b2] = 24;
    lift_c_png_init_filter_functions_neon(reinterpret_cast<long>(png));
    CHECK(at64(png, 0x4f8) == 0x87b010);
    CHECK(at64(png, 0x4f0) == 0x87b03c);
    CHECK(at64(png, 0x500) == 0x87b138);
    CHECK(at64(png, 0x508) == 0x87b2a4);

    std::memset(png, 0, sizeof png);
    png[0x2b2] = 32;
    lift_c_png_init_filter_functions_neon(reinterpret_cast<long>(png));
    CHECK(at64(png, 0x4f8) == 0x87b010);
    CHECK(at64(png, 0x4f0) == 0x87b0ac);
    CHECK(at64(png, 0x500) == 0x87b1d8);
    CHECK(at64(png, 0x508) == 0x87b410);

    std::memset(png, 0, sizeof png);
    png[0x2b2] = 8;
    lift_c_png_init_filter_functions_neon(reinterpret_cast<long>(png));
    CHECK(at64(png, 0x4f8) == 0x87b010);
    CHECK(at64(png, 0x4f0) == 0);
    CHECK(at64(png, 0x500) == 0);
    CHECK(at64(png, 0x508) == 0);

    if (g_failures == 0) std::printf("png_filters_neon_init_test: all checks passed\n");
    return g_failures == 0 ? 0 : 1;
}
