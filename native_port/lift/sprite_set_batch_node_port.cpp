#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Sprite::setBatchNode(SpriteBatchNode*) (ELF 0x716bec). The identity matrix is read through the
// pointer held in the PTR_IDENTITY slot, matching the ldp sequence from the disassembly.

namespace {

constexpr unsigned long kSetFlagSlot = 0x5a0;
constexpr unsigned long kBatchNodeOffset = 0x2d8;
constexpr unsigned long kAtlasIndexOffset = 0x2d0;
constexpr unsigned long kAtlasOffset = 0x2c8;
constexpr unsigned long kBatchNodeAtlasOffset = 0x2c8;
constexpr unsigned long kDirtyFlagOffset = 0x2e1;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

template <typename T>
T &field(void *base, unsigned long offset) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + offset);
}

void copy64(void *dst, unsigned long dstOffset, const void *src, unsigned long srcOffset) {
    std::memcpy(static_cast<unsigned char *>(dst) + dstOffset, static_cast<const unsigned char *>(src) + srcOffset, 8);
}

void sprite_set_batch_node(void *self, void *batchNode) {
    field<void *>(self, kBatchNodeOffset) = batchNode;
    if (batchNode == nullptr) {
        field<long>(self, kAtlasIndexOffset) = -1;
        field<long>(self, kAtlasOffset) = 0;
        field<unsigned char>(self, kDirtyFlagOffset) = 0;
        lift_icall(vtable_slot(self, kSetFlagSlot), self);

        const float x = field<float>(self, 0x3ec);
        const float y = field<float>(self, 0x3f0);
        field<std::uint32_t>(self, 0x424) = 0;
        field<std::uint32_t>(self, 0x454) = 0;
        field<std::uint32_t>(self, 0x40c) = 0;
        field<float>(self, 0x41c) = x;
        field<float>(self, 0x420) = y;
        field<float>(self, 0x450) = y;
        field<float>(self, 0x404) = x;
        field<float>(self, 0x44c) = x + field<float>(self, 0x3e0);
        field<float>(self, 0x408) = y + field<float>(self, 0x3e4);
        field<float>(self, 0x434) = x + field<float>(self, 0x3e0);
        field<float>(self, 0x438) = y + field<float>(self, 0x3e4);
        field<std::uint32_t>(self, 0x43c) = 0;
        return;
    }

    const auto identity = reinterpret_cast<const unsigned char *>(lift_load(&PTR_IDENTITY_00bc2df0, 0, 8));
    copy64(self, 0x2e4, identity, 0x00);
    copy64(self, 0x2ec, identity, 0x08);
    copy64(self, 0x2f4, identity, 0x10);
    copy64(self, 0x2fc, identity, 0x18);
    copy64(self, 0x304, identity, 0x20);
    copy64(self, 0x30c, identity, 0x28);
    copy64(self, 0x314, identity, 0x30);
    copy64(self, 0x31c, identity, 0x38);
    copy64(self, kAtlasOffset, batchNode, kBatchNodeAtlasOffset);
}

}  // namespace

static lift_fn_register lift_reg_sprite_set_batch_node(0x716becUL, reinterpret_cast<void *>(&sprite_set_batch_node));
