#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstring>

namespace {

// Bytes 0x00..0x1f come from literal-pool constants at ELF 0x8c7210 and 0x8c7220.
constexpr unsigned char kStSaveDataInit[32] = {
    0x32, 0, 0, 0, 0x32, 0, 0, 0, 0x32, 0, 0, 0, 0x01, 0, 0, 0,
    0,    0, 0, 0, 0,    0, 0, 0, 0x01, 0, 0, 0, 0,    0, 0, 0,
};

// CVPSystemData::StSaveData::StSaveData() (ELF 0x2e2f4c). Bytes 0x2d-0x2f and 0xfe-0xff are never written.
void cvp_system_data_st_save_data_ctor(void *self) {
    auto *p = static_cast<unsigned char *>(self);
    std::memcpy(p, kStSaveDataInit, sizeof(kStSaveDataInit));
    std::memset(p + 0x20, 0, 4);
    std::memset(p + 0x24, 0, 8);
    p[0x2c] = 0;
    std::memset(p + 0x30, 0, 8);
    std::memset(p + 0x38, 0, 0xf8 - 0x38);
    std::memset(p + 0xf8, 0, 4);
    std::memset(p + 0xfc, 0, 2);
    std::memset(p + 0x100, 0, 8);
    std::memset(p + 0x108, 0, 4);
    std::memset(p + 0x10c, 0, 0x18c - 0x10c);
    const uint32_t one = 1;
    std::memcpy(p + 0x18c, &one, sizeof(one));
    std::memset(p + 0x190, 0, 0x400);
}

}  // namespace

static lift_fn_register lift_reg_cvp_system_data_st_save_data_ctor(
    0x2e2f4cUL, reinterpret_cast<void *>(&cvp_system_data_st_save_data_ctor));
