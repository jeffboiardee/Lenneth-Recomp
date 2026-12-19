#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of CSprSSBP::StInfoSSAE::SetPos (ELF 0x2e5d8c), SetScale (0x2e7658), and SetDisp (0x2e7670).
// Each only writes fields of the StInfoSSAE object. Offsets are from the Ghidra decompile.

namespace {

std::uint64_t st_info_ssae_set_pos(void *self, float x, float y) {
    auto *bytes = static_cast<unsigned char *>(self);
    std::memcpy(bytes + 0x3c, &x, sizeof x);
    std::memcpy(bytes + 0x40, &y, sizeof y);
    std::memcpy(bytes + 0x50, bytes + 0x44, sizeof(std::uint32_t));
    std::memcpy(bytes + 0x48, bytes + 0x3c, sizeof(std::uint64_t));
    return 1;
}

std::uint64_t st_info_ssae_set_scale(void *self, float x, float y) {
    auto *bytes = static_cast<unsigned char *>(self);
    std::memcpy(bytes + 0x54, &x, sizeof x);
    std::memcpy(bytes + 0x58, &y, sizeof y);
    const float one = 1.0f;
    std::memcpy(bytes + 0x5c, &one, sizeof one);
    return 1;
}

std::uint64_t st_info_ssae_set_disp(void *self, bool visible) {
    static_cast<unsigned char *>(self)[0xa1] = visible ? 1 : 0;
    return 1;
}

static lift_fn_register lift_reg_st_info_ssae_set_pos(0x2e5d8cUL, reinterpret_cast<void *>(&st_info_ssae_set_pos));
static lift_fn_register lift_reg_st_info_ssae_set_scale(0x2e7658UL, reinterpret_cast<void *>(&st_info_ssae_set_scale));
static lift_fn_register lift_reg_st_info_ssae_set_disp(0x2e7670UL, reinterpret_cast<void *>(&st_info_ssae_set_disp));

}  // namespace
