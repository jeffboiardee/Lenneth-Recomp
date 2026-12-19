#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand ports of the cocos2d::Node setters that Sprite calls (0x6ff178, 0x6ff23c, 0x6ff260, 0x6ff32c, 0x6ff3c0), and of
// the Sprite setters FSprite uses (0x30ae48, 0x715f84, 0x716454, 0x7164c0, 0x71601c, 0x716088, 0x71652c, 0x7165a0).
// Each Sprite setter runs its Node base setter, then sets the Sprite dirty byte (+0x2e1) once. The first dirty
// pass calls the virtual setDirty (slot 0x5a0) and, when children exist, setDirtyRecursively (slot 0x610).
// Divergence: setDirtyRecursively tests a child with its vptr against Sprite's vtable instead of __dynamic_cast,
// which is a placeholder in this runtime. Subclasses of Sprite are not recursed into.

namespace {

constexpr std::uint64_t kSpriteDirtyFlag = 0x2e1;
constexpr std::uint64_t kSpriteSetDirtySlot = 0x5a0;
constexpr std::uint64_t kSpriteDirtyRecursiveSlot = 0x610;
constexpr std::uint64_t kNodeSetPositionVec2Slot = 0xb8;

unsigned char *node_bytes(void *obj) {
    return reinterpret_cast<unsigned char *>(obj);
}

void *vtable_slot(void *obj, std::uint64_t offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

float &node_float(void *obj, std::uint64_t offset) {
    return *reinterpret_cast<float *>(node_bytes(obj) + offset);
}

void set_node_dirty_flags(void *obj) {
    unsigned char *node = node_bytes(obj);
    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
}

void *sprite_vtable() {
    return reinterpret_cast<void *>(&LIFT_DATA_AT(0xa99198));
}

void **child_begin(void *self) {
    return *reinterpret_cast<void ***>(node_bytes(self) + 0x160);
}

void **child_end(void *self) {
    return *reinterpret_cast<void ***>(node_bytes(self) + 0x168);
}

// Node::setScale(float, float), 0x6ff178. Changes x and y only.
void node_set_scale_xy(void *self, float x, float y) {
    if (node_float(self, 0x2c) == x && node_float(self, 0x30) == y) {
        return;
    }
    node_float(self, 0x2c) = x;
    node_float(self, 0x30) = y;
    set_node_dirty_flags(self);
}

// Node::setPosition(Vec2 const&), 0x6ff23c. Dispatches through the virtual setPosition(float, float) at slot 0xb8.
void node_set_position_vec2(void *self, const float *pos) {
    lift_icall(vtable_slot(self, kNodeSetPositionVec2Slot), self, pos[0], pos[1]);
}

// Node::setPosition(float, float), 0x6ff260. Also clears the byte at +0x4c.
void node_set_position_xy(void *self, float x, float y) {
    if (node_float(self, 0x38) == x && node_float(self, 0x3c) == y) {
        return;
    }
    node_float(self, 0x38) = x;
    node_float(self, 0x3c) = y;
    set_node_dirty_flags(self);
    node_bytes(self)[0x4c] = 0;
}

// Node::setPositionZ(float), 0x6ff32c.
void node_set_position_z(void *self, float z) {
    if (node_float(self, 0x40) == z) {
        return;
    }
    set_node_dirty_flags(self);
    node_float(self, 0x40) = z;
}

// Node::setVisible(bool), 0x6ff3c0. Only bit 0 of the argument is used.
void node_set_visible(void *self, unsigned int visible) {
    unsigned char *node = node_bytes(self);
    const unsigned char value = static_cast<unsigned char>(visible & 1);
    if (node[0x1e1] == value) {
        return;
    }
    node[0x1e1] = value;
    if (value != 0) {
        set_node_dirty_flags(self);
    }
}

void sprite_mark_dirty(void *self) {
    unsigned char *sprite = node_bytes(self);
    if (sprite[kSpriteDirtyFlag] != 0) {
        return;
    }
    sprite[kSpriteDirtyFlag] = 1;
    lift_icall(vtable_slot(self, kSpriteSetDirtySlot), self, 1);
    if (child_begin(self) != child_end(self)) {
        lift_icall(vtable_slot(self, kSpriteDirtyRecursiveSlot), self, 1);
    }
}

// Sprite::setDirty(bool), 0x30ae48. Stores the flag at +0x2e0.
void sprite_set_dirty(void *self, unsigned int flag) {
    node_bytes(self)[0x2e0] = static_cast<unsigned char>(flag & 1);
}

// Sprite::setDirtyRecursively(bool), 0x715f84.
void sprite_set_dirty_recursively(void *self, unsigned int flag) {
    const unsigned char value = static_cast<unsigned char>(flag & 1);
    node_bytes(self)[kSpriteDirtyFlag] = value;
    lift_icall(vtable_slot(self, kSpriteSetDirtySlot), self, value);

    void **end = child_end(self);
    for (void **it = child_begin(self); it != end; ++it) {
        void *child = *it;
        if (child == nullptr || *reinterpret_cast<void **>(child) != sprite_vtable()) {
            continue;
        }
        lift_icall(vtable_slot(child, kSpriteDirtyRecursiveSlot), child, 1);
    }
}

// Sprite::setScale(float, float), 0x716454.
void sprite_set_scale_xy(void *self, float x, float y) {
    node_set_scale_xy(self, x, y);
    sprite_mark_dirty(self);
}

// Sprite::setPositionZ(float), 0x7164c0.
void sprite_set_position_z(void *self, float z) {
    node_set_position_z(self, z);
    sprite_mark_dirty(self);
}

// Sprite::setPosition(Vec2 const&), 0x71601c.
void sprite_set_position_vec2(void *self, const float *pos) {
    node_set_position_vec2(self, pos);
    sprite_mark_dirty(self);
}

// Sprite::setPosition(float, float), 0x716088.
void sprite_set_position_xy(void *self, float x, float y) {
    node_set_position_xy(self, x, y);
    sprite_mark_dirty(self);
}

// Sprite::setAnchorPoint(Vec2 const&), 0x71652c. Calls Node::setAnchorPoint at 0x6ff3fc, which is registered elsewhere.
void sprite_set_anchor_point(void *self, const void *anchor) {
    lift_fcall(0x6ff3fcUL, self, anchor);
    sprite_mark_dirty(self);
}

// Sprite::setVisible(bool), 0x7165a0.
void sprite_set_visible(void *self, unsigned int visible) {
    node_set_visible(self, visible);
    sprite_mark_dirty(self);
}

}  // namespace

static lift_fn_register lift_reg_node_set_scale_xy(0x6ff178UL, reinterpret_cast<void *>(&node_set_scale_xy));
static lift_fn_register lift_reg_node_set_position_vec2(0x6ff23cUL, reinterpret_cast<void *>(&node_set_position_vec2));
static lift_fn_register lift_reg_node_set_position_xy(0x6ff260UL, reinterpret_cast<void *>(&node_set_position_xy));
static lift_fn_register lift_reg_node_set_position_z(0x6ff32cUL, reinterpret_cast<void *>(&node_set_position_z));
static lift_fn_register lift_reg_node_set_visible(0x6ff3c0UL, reinterpret_cast<void *>(&node_set_visible));
static lift_fn_register lift_reg_sprite_set_dirty(0x30ae48UL, reinterpret_cast<void *>(&sprite_set_dirty));
static lift_fn_register lift_reg_sprite_set_dirty_recursively(0x715f84UL, reinterpret_cast<void *>(&sprite_set_dirty_recursively));
static lift_fn_register lift_reg_sprite_set_scale_xy(0x716454UL, reinterpret_cast<void *>(&sprite_set_scale_xy));
static lift_fn_register lift_reg_sprite_set_position_z(0x7164c0UL, reinterpret_cast<void *>(&sprite_set_position_z));
static lift_fn_register lift_reg_sprite_set_position_vec2(0x71601cUL, reinterpret_cast<void *>(&sprite_set_position_vec2));
static lift_fn_register lift_reg_sprite_set_position_xy(0x716088UL, reinterpret_cast<void *>(&sprite_set_position_xy));
static lift_fn_register lift_reg_sprite_set_anchor_point(0x71652cUL, reinterpret_cast<void *>(&sprite_set_anchor_point));
static lift_fn_register lift_reg_sprite_set_visible(0x7165a0UL, reinterpret_cast<void *>(&sprite_set_visible));
