// Hand port of the libpng row unfilters that png_read_filter_row dispatches through its filter table
// (struct offsets 0x4f0..0x508). Ghidra emitted the table entries as code labels with no bodies.
// Filter order matches the PNG specification: sub, up, avg, paeth. Each entry takes
// (png_row_info*, row, prev_row), and png_row_info holds rowbytes at +0x8 and pixel_depth at +0x13.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

namespace {

struct RowInfo {
    size_t rowbytes;
    size_t bpp;
};

RowInfo read_row_info(const void *ri) {
    const unsigned char *p = static_cast<const unsigned char *>(ri);
    RowInfo info;
    std::memcpy(&info.rowbytes, p + 0x8, sizeof info.rowbytes);
    info.bpp = static_cast<size_t>((p[0x13] + 7) >> 3);
    return info;
}

void unfilter_sub(const void *ri, uint8_t *row, const uint8_t *) {
    RowInfo v = read_row_info(ri);
    for (size_t i = v.bpp; i < v.rowbytes; ++i) {
        row[i] = static_cast<uint8_t>(row[i] + row[i - v.bpp]);
    }
}

void unfilter_up(const void *ri, uint8_t *row, const uint8_t *prev) {
    RowInfo v = read_row_info(ri);
    for (size_t i = 0; i < v.rowbytes; ++i) {
        row[i] = static_cast<uint8_t>(row[i] + prev[i]);
    }
}

void unfilter_avg(const void *ri, uint8_t *row, const uint8_t *prev) {
    RowInfo v = read_row_info(ri);
    size_t prefix = v.bpp < v.rowbytes ? v.bpp : v.rowbytes;
    for (size_t i = 0; i < prefix; ++i) {
        row[i] = static_cast<uint8_t>(row[i] + (prev[i] >> 1));
    }
    for (size_t i = prefix; i < v.rowbytes; ++i) {
        row[i] = static_cast<uint8_t>(row[i] + ((row[i - v.bpp] + prev[i]) >> 1));
    }
}

uint8_t paeth_predictor(int a, int b, int c) {
    int p = a + b - c;
    int pa = std::abs(p - a);
    int pb = std::abs(p - b);
    int pc = std::abs(p - c);
    if (pa <= pb && pa <= pc) return static_cast<uint8_t>(a);
    if (pb <= pc) return static_cast<uint8_t>(b);
    return static_cast<uint8_t>(c);
}

void unfilter_paeth(const void *ri, uint8_t *row, const uint8_t *prev) {
    RowInfo v = read_row_info(ri);
    size_t prefix = v.bpp < v.rowbytes ? v.bpp : v.rowbytes;
    for (size_t i = 0; i < prefix; ++i) {
        row[i] = static_cast<uint8_t>(row[i] + prev[i]);
    }
    for (size_t i = prefix; i < v.rowbytes; ++i) {
        uint8_t predictor = paeth_predictor(row[i - v.bpp], prev[i], prev[i - v.bpp]);
        row[i] = static_cast<uint8_t>(row[i] + predictor);
    }
}

}  // namespace

extern "C" void lift_c_LAB_00966610(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966610");
extern "C" void lift_c_LAB_00966610(void *ri, uint8_t *row, const uint8_t *prev) {
    unfilter_sub(ri, row, prev);
}

extern "C" void lift_c_LAB_00966a98(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966a98");
extern "C" void lift_c_LAB_00966a98(void *ri, uint8_t *row, const uint8_t *prev) {
    unfilter_up(ri, row, prev);
}

extern "C" void lift_c_LAB_00966f04(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00966f04");
extern "C" void lift_c_LAB_00966f04(void *ri, uint8_t *row, const uint8_t *prev) {
    unfilter_avg(ri, row, prev);
}

extern "C" void lift_c_LAB_009679ac(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_009679ac");
extern "C" void lift_c_LAB_009679ac(void *ri, uint8_t *row, const uint8_t *prev) {
    unfilter_paeth(ri, row, prev);
}

extern "C" void lift_c_LAB_00967a40(void *ri, uint8_t *row, const uint8_t *prev) LIFT_C_LABEL("LAB_00967a40");
extern "C" void lift_c_LAB_00967a40(void *ri, uint8_t *row, const uint8_t *prev) {
    unfilter_paeth(ri, row, prev);
}
