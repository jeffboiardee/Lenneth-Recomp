#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"

namespace {

// CMenuManager::CMenuManager() (ELF 0x327218). The 16-byte value at 0x20 is loaded from rodata at 0x8dd390.
void cmenu_manager_ctor(void *self) {
    static const std::uint32_t kLanes[4] = {0xffffffffu, 0u, 0u, 0xffffffffu};
    auto *base = static_cast<unsigned char *>(self);
    std::memset(base + 0x00, 0, 0x10);
    std::memset(base + 0x10, 0, 0x10);
    std::memcpy(base + 0x20, kLanes, sizeof(kLanes));
    const std::uint32_t one = 1;
    std::memcpy(base + 0x30, &one, sizeof(one));
    const std::uint16_t one16 = 1;
    std::memcpy(base + 0x34, &one16, sizeof(one16));
    std::memset(base + 0x38, 0, 0x08);
    std::memset(base + 0x40, 0, 0x10);
    const std::uint32_t zero = 0;
    std::memcpy(base + 0x50, &zero, sizeof(zero));
}

lift_fn_register lift_reg_cmenu_manager_ctor(0x327218UL, reinterpret_cast<void *>(&cmenu_manager_ctor));

}  // namespace
