#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Sprite::updateColor() (ELF 0x7166f8).
// Packs (r, g, b, opacity) into the quad color word, premultiplies r/g/b by opacity when modifyRGB is set,
// writes the word into every quad vertex, then pushes the quad to the batch atlas or flags the batch node.

namespace {

constexpr unsigned long kRedOffset = 0x1f2;
constexpr unsigned long kGreenOffset = 0x1f3;
constexpr unsigned long kBlueOffset = 0x1f4;
constexpr unsigned long kOpacityOffset = 0x1f0;
constexpr unsigned long kModifyRGBOffset = 0x4b0;
constexpr unsigned long kVertexCountOffset = 0x4a0;
constexpr unsigned long kVertexArrayOffset = 0x490;
constexpr unsigned long kVertexStride = 0x18;
constexpr unsigned long kVertexColorOffset = 0xc;
constexpr unsigned long kBatchNodeOffset = 0x2d8;
constexpr unsigned long kAtlasIndexOffset = 0x2d0;
constexpr unsigned long kAtlasOffset = 0x2c8;
constexpr unsigned long kQuadOffset = 0x404;
constexpr unsigned long kUpdateQuadFn = 0x786ee4;
constexpr unsigned long kUpdateBatchSlot = 0x5a0;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

void sprite_update_color(void *self) {
    auto *bytes = static_cast<unsigned char *>(self);

    unsigned char color[4] = {bytes[kRedOffset], bytes[kGreenOffset], bytes[kBlueOffset], bytes[kOpacityOffset]};
    if (bytes[kModifyRGBOffset] != 0) {
        float alpha = static_cast<float>(bytes[kOpacityOffset]) / 255.0f;
        for (int channel = 0; channel < 3; ++channel) {
            color[channel] = static_cast<unsigned char>(static_cast<int>(alpha * static_cast<float>(color[channel])));
        }
    }
    std::uint32_t packed = 0;
    std::memcpy(&packed, color, sizeof(packed));

    int vertex_count = *reinterpret_cast<int *>(bytes + kVertexCountOffset);
    if (vertex_count > 0) {
        auto *vertices = *reinterpret_cast<unsigned char **>(bytes + kVertexArrayOffset);
        for (int i = 0; i < vertex_count; ++i) {
            *reinterpret_cast<std::uint32_t *>(vertices + kVertexColorOffset + i * kVertexStride) = packed;
        }
    }

    if (*reinterpret_cast<void **>(bytes + kBatchNodeOffset) != nullptr) {
        long atlas_index = *reinterpret_cast<long *>(bytes + kAtlasIndexOffset);
        if (atlas_index == -1) {
            lift_icall(vtable_slot(self, kUpdateBatchSlot), self, 1);
        } else {
            void *atlas = *reinterpret_cast<void **>(bytes + kAtlasOffset);
            lift_fcall(kUpdateQuadFn, atlas, bytes + kQuadOffset, atlas_index);
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_sprite_update_color(0x7166f8UL, reinterpret_cast<void *>(&sprite_update_color));
