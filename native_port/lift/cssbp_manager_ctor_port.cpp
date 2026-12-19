#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"

namespace {

// CSSBPManager::CSSBPManager() (ELF 0x2e3b88). Each of the 32 slots has a 0x14 stride, and each slot's 16-byte value
// comes from rodata at 0x8c7340, which is {0, 0, 0, 1.0f}.
void cssbp_manager_ctor(void *self) {
    static const std::uint8_t kSlotValue[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x80, 0x3f};
    auto *base = static_cast<unsigned char *>(self);
    std::memset(base, 0, 0x60);
    for (std::size_t offset = 0; offset != 0x280; offset += 0x14) {
        std::memcpy(base + offset + 0x60, kSlotValue, sizeof(kSlotValue));
        const std::uint16_t zero16 = 0;
        std::memcpy(base + offset + 0x70, &zero16, sizeof(zero16));
    }
    base[0x70] = 1;
}

lift_fn_register lift_reg_cssbp_manager_ctor(0x2e3b88UL, reinterpret_cast<void *>(&cssbp_manager_ctor));

}  // namespace
