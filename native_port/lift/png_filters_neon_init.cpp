// Hand port of png_init_filter_functions_neon (0x97afa0). Fills the png_struct filter table with the NEON row
// unfilters. The filter entries are pointer-valued globals in the data image, so each slot holds an original vaddr
// that lift_icall resolves later. bpp is taken from pixel depth at +0x2b2, the value png_read_filter_row computes
// as (pixel_depth + 7) >> 3. The generated caller passes only png, so the port does not read a second argument.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

namespace {

constexpr std::uintptr_t kPixDepthIn = 0x2b2;
constexpr std::uintptr_t kFilterSub = 0x4f0;
constexpr std::uintptr_t kFilterUp = 0x4f8;
constexpr std::uintptr_t kFilterAvg = 0x500;
constexpr std::uintptr_t kFilterPaeth = 0x508;

// Original vaddrs of the NEON row-filter code, read from the data image slots.
constexpr std::uintptr_t kSlotUp = 0xac1ae0;
constexpr std::uintptr_t kSlotSub3 = 0xac3ce0;
constexpr std::uintptr_t kSlotAvg3 = 0xac4778;
constexpr std::uintptr_t kSlotPaeth3 = 0xac03c0;
constexpr std::uintptr_t kSlotSub4 = 0xac2308;
constexpr std::uintptr_t kSlotAvg4 = 0xac0928;
constexpr std::uintptr_t kSlotPaeth4 = 0xac2958;

void copy_slot(unsigned char *png, std::uintptr_t off, std::uintptr_t slot_vaddr) {
    std::uint64_t value;
    std::memcpy(&value, lift_data_base + (slot_vaddr - LIFT_DATA_IMAGE_LO), sizeof value);
    std::memcpy(png + off, &value, sizeof value);
}

}  // namespace

extern "C" long lift_c_png_init_filter_functions_neon(long png_addr) LIFT_C_LABEL("png_init_filter_functions_neon");
extern "C" long lift_c_png_init_filter_functions_neon(long png_addr) {
    auto *png = reinterpret_cast<unsigned char *>(png_addr);
    unsigned bpp = (png[kPixDepthIn] + 7u) >> 3;

    copy_slot(png, kFilterUp, kSlotUp);
    if (bpp == 3) {
        copy_slot(png, kFilterSub, kSlotSub3);
        copy_slot(png, kFilterAvg, kSlotAvg3);
        copy_slot(png, kFilterPaeth, kSlotPaeth3);
    } else if (bpp == 4) {
        copy_slot(png, kFilterSub, kSlotSub4);
        copy_slot(png, kFilterAvg, kSlotAvg4);
        copy_slot(png, kFilterPaeth, kSlotPaeth4);
    }
    return 0;
}
