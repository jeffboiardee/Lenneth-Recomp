#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::TextureAtlas::updateQuad(V3F_C4B_T2F_Quad*, long) (ELF 0x786ee4).
// Copies one 0x60-byte quad into the atlas array at index * 0x60, grows the count to index + 1,
// and marks the atlas dirty.

namespace {

constexpr unsigned long kQuadArrayOffset = 0x40;
constexpr unsigned long kCountOffset = 0x28;
constexpr unsigned long kDirtyOffset = 0x24;
constexpr unsigned long kQuadBytes = 0x60;

void texture_atlas_update_quad(void *atlas, void *quad, long index) {
    auto *bytes = static_cast<unsigned char *>(atlas);
    long count = *reinterpret_cast<long *>(bytes + kCountOffset);
    if (count <= index + 1) {
        count = index + 1;
    }
    *reinterpret_cast<long *>(bytes + kCountOffset) = count;

    auto *dest_base = *reinterpret_cast<unsigned char **>(bytes + kQuadArrayOffset);
    std::memcpy(dest_base + static_cast<unsigned long>(index) * kQuadBytes, quad, kQuadBytes);
    bytes[kDirtyOffset] = 1;
}

}  // namespace

static lift_fn_register lift_reg_texture_atlas_update_quad(0x786ee4UL, reinterpret_cast<void *>(&texture_atlas_update_quad));
