// Hand port of cocos2d::Sprite::sortAllChildren() (ELF 0x715e88; the generated body inlines std::sort with a
// lambda type). Sorts through the hand-ported Node::sortAllChildren, then, under a batch node, re-sorts every
// child sprite's atlas index through vtable slot 0x2a0 (Sprite::sortAllChildren) as the original does.
#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kNodeSortAllChildren = 0x700e70UL;
constexpr unsigned long kReorderDirty = 0x1e3;
constexpr unsigned long kBatchNode = 0x2d8;
constexpr unsigned long kChildrenBegin = 0x160;
constexpr unsigned long kChildrenEnd = 0x168;

void sprite_sort_all_children(unsigned char *self) {
    if (self[kReorderDirty] == 0) {
        return;
    }
    lift_fcall(kNodeSortAllChildren, static_cast<void *>(self));
    if (*reinterpret_cast<void **>(self + kBatchNode) != nullptr) {
        auto **begin = *reinterpret_cast<unsigned char ***>(self + kChildrenBegin);
        auto **end = *reinterpret_cast<unsigned char ***>(self + kChildrenEnd);
        for (auto **it = begin; it != end; ++it) {
            lift_icall(reinterpret_cast<void *>(*reinterpret_cast<std::uintptr_t *>(*it) + 0x2a0), *it);
        }
    }
    self[kReorderDirty] = 0;
}

}  // namespace

static lift_fn_register lift_reg_sprite_sort_all_children(0x715e88UL, reinterpret_cast<void *>(&sprite_sort_all_children));
