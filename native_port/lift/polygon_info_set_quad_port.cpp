#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::PolygonInfo::setQuad(V3F_C4B_T2F_Quad*) (ELF 0x7212b0). Frees any owned vertex array
// (cookie at -8), then stores the quad pointer and the two static defaults.

namespace {

void polygon_info_set_quad(void *self, void *quad) {
    auto *b = static_cast<unsigned char *>(self);
    if (b[0x40] != 0) {
        auto *array = *reinterpret_cast<unsigned char **>(b + 0x28);
        if (array != nullptr) {
            ::operator delete[](array - 8);
            *reinterpret_cast<void **>(b + 0x28) = nullptr;
        }
        auto *owned = *reinterpret_cast<void **>(b + 0x30);
        if (owned != nullptr) {
            ::operator delete[](owned);
            *reinterpret_cast<void **>(b + 0x30) = nullptr;
        }
    }
    b[0x40] = 0;
    *reinterpret_cast<void **>(b + 0x28) = quad;
    *reinterpret_cast<void **>(b + 0x30) = &LIFT_DATA_AT(0xb14b04);
    const std::uint64_t default_value = *reinterpret_cast<std::uint64_t *>(&LIFT_DATA_AT(0x943828));
    std::memcpy(b + 0x38, &default_value, sizeof(default_value));
}

}  // namespace

static lift_fn_register lift_reg_polygon_info_set_quad(0x7212b0UL, reinterpret_cast<void *>(&polygon_info_set_quad));
