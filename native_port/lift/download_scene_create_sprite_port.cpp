#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of DownloadScene::createSprite(char const*, int), 0x31f798. It allocates an FSprite (0x18 bytes),
// attaches it to the parent Node held in the global at 0xac4868, and applies the fixed texture and vertex rects.

namespace {

constexpr unsigned long kFSpriteSize = 0x18;

// Reads a float through a data slot that holds a host pointer to the float.
float float_global(unsigned long slot_vaddr) {
    return *reinterpret_cast<const float *>(lift_load(&LIFT_DATA_AT(slot_vaddr), 0, 8));
}

// Returns the parent Node the sprite is attached to: the pointer at 0xac4868, its word at +8.
void *parent_node() {
    auto *holder = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac4868), 0, 8));
    return reinterpret_cast<void *>(lift_load(holder, 8, 8));
}

// DownloadScene::createSprite(char const*, int). The this pointer is unused, as in the binary.
void *download_scene_create_sprite(void *, const char *name, int z) {
    void *sprite = ::operator new(kFSpriteSize);
    lift_fcall(0x3a8cdcUL, sprite, parent_node(), z, name);

    lift_fcall(0x3a90a4UL, sprite, 1.0f, 1.0f);
    lift_fcall(0x3a90bcUL, sprite, static_cast<unsigned char>(255));
    lift_fcall(0x3a8f80UL, sprite, 0.0f, 0.0f);
    lift_fcall(0x3a91a8UL, sprite, 9729, 9729, 33071, 33071);

    const float a = float_global(0xac2450);
    const float w = float_global(0xac5f48);
    const float h = float_global(0xac2b40);
    lift_fcall(0x3a9230UL, sprite, -a, (w - 720.0f) * -0.5f, h, w);
    lift_fcall(0x3a929cUL, sprite, 0.0f, 0.0f, h, w);
    return sprite;
}

}  // namespace

static lift_fn_register lift_reg_download_scene_create_sprite(0x31f798UL, reinterpret_cast<void *>(&download_scene_create_sprite));
