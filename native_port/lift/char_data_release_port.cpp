#include <cstddef>
#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of forceDeleteCocosNode<cocos2d::Sprite> (ELF 0x3cbf14), FontCharManager::CHAR_DATA::releaseEdge
// (0x3cbd9c), and releaseShadow (0x3cbee0).
//   CHAR_DATA: +0x18 shadow Sprite, +0x20..+0x58 edge Sprites, +0x90 and +0x94 and +0x9c and +0xa0 u32, +0xb9 flag.
//   Sprite vtable: +0x8 deleting dtor, +0x250 receiver-only getter, +0x268 called with (node, 1).

namespace {

constexpr unsigned long kRefRelease = 0x74f474UL;
constexpr std::size_t kRefCountOff = 0x8;

constexpr std::size_t kShadowSprite = 0x18;
constexpr std::size_t kShadowWidth = 0x90;
constexpr std::size_t kShadowColour = 0x9c;
constexpr std::size_t kShadowFlag = 0xb9;
constexpr std::size_t kEdgeWidth = 0x94;
constexpr std::size_t kEdgeColour = 0xa0;
constexpr std::size_t kEdgeSprites[] = {0x20, 0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58};

unsigned char *bytes(void *p) { return static_cast<unsigned char *>(p); }

void *&slot_at(void *obj, std::size_t off) { return *reinterpret_cast<void **>(bytes(obj) + off); }

void set_u32(void *obj, std::size_t off, std::uint32_t value) {
    *reinterpret_cast<std::uint32_t *>(bytes(obj) + off) = value;
}

// Vtable entry at `off` for `obj`. lift_icall reads the target address stored there.
void *vtable_slot(void *obj, std::size_t off) { return bytes(*static_cast<void **>(obj)) + off; }

// cocos2d::Ref keeps its reference count as an int at +0x8. Ref::retain (0x74f464) and getReferenceCount
// (0x74f4c8) are not registered, so they are read and written here directly.
int ref_count(void *ref) { return *reinterpret_cast<int *>(bytes(ref) + kRefCountOff); }
void ref_retain(void *ref) { ++*reinterpret_cast<int *>(bytes(ref) + kRefCountOff); }

void force_delete_sprite(void **slot) {
    void *sprite = *slot;
    if (sprite == nullptr) return;

    if (ref_count(sprite) == 0) ref_retain(sprite);
    ref_retain(sprite);

    if (lift_icall(vtable_slot(sprite, 0x250), sprite) != 0) {
        lift_icall(vtable_slot(sprite, 0x268), sprite, 1);
    }

    int refs = ref_count(sprite);
    while (refs > 1) {
        lift_fcall(kRefRelease, sprite);
        refs = ref_count(sprite);
    }

    lift_icall(vtable_slot(sprite, 0x8), sprite);
    *slot = nullptr;
}

void release_edge(void *self) {
    for (std::size_t off : kEdgeSprites) {
        if (slot_at(self, off) == nullptr) continue;
        force_delete_sprite(reinterpret_cast<void **>(bytes(self) + off));
        set_u32(self, kEdgeWidth, 0);
        set_u32(self, kEdgeColour, 0);
    }
}

void release_shadow(void *self) {
    if (slot_at(self, kShadowSprite) == nullptr) return;
    force_delete_sprite(reinterpret_cast<void **>(bytes(self) + kShadowSprite));
    set_u32(self, kShadowWidth, 0);
    set_u32(self, kShadowColour, 0);
    bytes(self)[kShadowFlag] = 0;
}

std::uint64_t force_delete_sprite_entry(void *slot) {
    force_delete_sprite(static_cast<void **>(slot));
    return 0;
}

std::uint64_t release_edge_entry(void *self) {
    release_edge(self);
    return 0;
}

std::uint64_t release_shadow_entry(void *self) {
    release_shadow(self);
    return 0;
}

}  // namespace

static lift_fn_register lift_reg_force_delete_sprite(0x3cbf14UL, reinterpret_cast<void *>(&force_delete_sprite_entry));
static lift_fn_register lift_reg_char_data_release_edge(0x3cbd9cUL, reinterpret_cast<void *>(&release_edge_entry));
static lift_fn_register lift_reg_char_data_release_shadow(0x3cbee0UL, reinterpret_cast<void *>(&release_shadow_entry));
