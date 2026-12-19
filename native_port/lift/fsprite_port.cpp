#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of FSprite, a thin wrapper that owns a cocos2d::Sprite (+0), its parent Node (+8), and a z order (+0x10).
// Each setter forwards to the Sprite through the raw vtable slots from the disassembly, skipping when no sprite is held.

namespace {

struct Rect {
    float x, y, w, h;
};

struct TexParams {
    std::int32_t min_filter, mag_filter, wrap_s, wrap_t;
};

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

void *vtable_slot(void *obj, std::uint64_t offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

void *&sprite_of(void *self) {
    return *reinterpret_cast<void **>(self);
}

void *&parent_of(void *self) {
    return *reinterpret_cast<void **>(bytes(self) + 0x8);
}

// FSprite::FSprite(cocos2d::Node *parent, int z, char const *name), 0x3a8cdc.
void fsprite_ctor(void *self, void *parent, int z, const char *name) {
    std::memset(self, 0, 0x18);
    lift_string str;
    lift_string_lift_string(&str, name);
    void *sprite = reinterpret_cast<void *>(lift_fcall(0x714668UL, &str));
    if (str.lift_bytes[0] & 1) {
        void *data;
        std::memcpy(&data, str.lift_bytes + 16, sizeof data);
        std::free(data);
    }

    sprite_of(self) = sprite;
    parent_of(self) = parent;
    *reinterpret_cast<std::int32_t *>(bytes(self) + 0x10) = z;
    lift_icall(vtable_slot(parent, 0x200), parent, sprite, z);
}

// FSprite::~FSprite, 0x3a8da0. Removes the sprite from its parent with cleanup set.
void fsprite_dtor(void *self) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        lift_icall(vtable_slot(parent_of(self), 0x270), parent_of(self), sprite, 1);
    }
}

// FSprite::setScale(float, float), 0x3a90a4.
void fsprite_set_scale(void *self, float x, float y) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        lift_icall(vtable_slot(sprite, 0x90), sprite, x, y);
    }
}

// FSprite::setPosition(float, float), 0x3a8fe0.
void fsprite_set_position(void *self, float x, float y) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        float point[2] = {x, y};
        lift_icall(vtable_slot(sprite, 0x98), sprite, static_cast<void *>(point));
    }
}

// FSprite::setColor(unsigned char, unsigned char, unsigned char), 0x3a9040.
void fsprite_set_color(void *self, unsigned char r, unsigned char g, unsigned char b) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        unsigned char color[3] = {r, g, b};
        lift_icall(vtable_slot(sprite, 0x4b0), sprite, static_cast<void *>(color));
    }
}

// FSprite::setOpacity(unsigned char), 0x3a90bc.
void fsprite_set_opacity(void *self, unsigned char opacity) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        lift_icall(vtable_slot(sprite, 0x480), sprite, opacity);
    }
}

// FSprite::setAnchorPoint(float, float), 0x3a8f80.
void fsprite_set_anchor_point(void *self, float x, float y) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        float point[2] = {x, y};
        lift_icall(vtable_slot(sprite, 0x138), sprite, static_cast<void *>(point));
    }
}

// FSprite::setTexParameters(int, int, int, int), 0x3a91a8. Applies the parameters to the sprite's texture, if any.
void fsprite_set_tex_parameters(void *self, int min_filter, int mag_filter, int wrap_s, int wrap_t) {
    void *sprite = sprite_of(self);
    if (sprite == nullptr) {
        return;
    }
    void *texture = reinterpret_cast<void *>(lift_icall(vtable_slot(sprite, 0x538), sprite));
    if (texture != nullptr) {
        TexParams params{min_filter, mag_filter, wrap_s, wrap_t};
        lift_fcall(0x2cd800UL, texture, &params);
    }
}

// FSprite::setTextureRect(float, float, float, float), 0x3a9230.
void fsprite_set_texture_rect(void *self, float x, float y, float w, float h) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        Rect rect{x, y, w, h};
        lift_icall(vtable_slot(sprite, 0x540), sprite, static_cast<void *>(&rect));
    }
}

// FSprite::setVertexRect(float, float, float, float), 0x3a929c. The rect is (0, 0, w, h); the sprite's content size is (x, y).
void fsprite_set_vertex_rect(void *self, float x, float y, float w, float h) {
    void *sprite = sprite_of(self);
    if (sprite != nullptr) {
        Rect rect{0.0f, 0.0f, w, h};
        lift_icall(vtable_slot(sprite, 0x550), sprite, static_cast<void *>(&rect));
        lift_icall(vtable_slot(sprite, 0xb8), sprite, x, y);
    }
}

}  // namespace

static lift_fn_register lift_reg_fsprite_ctor(0x3a8cdcUL, reinterpret_cast<void *>(&fsprite_ctor));
static lift_fn_register lift_reg_fsprite_dtor(0x3a8da0UL, reinterpret_cast<void *>(&fsprite_dtor));
static lift_fn_register lift_reg_fsprite_set_scale(0x3a90a4UL, reinterpret_cast<void *>(static_cast<void (*)(void *, float, float)>(&fsprite_set_scale)));
static lift_fn_register lift_reg_fsprite_set_position(0x3a8fe0UL, reinterpret_cast<void *>(static_cast<void (*)(void *, float, float)>(&fsprite_set_position)));
static lift_fn_register lift_reg_fsprite_set_color(0x3a9040UL, reinterpret_cast<void *>(static_cast<void (*)(void *, unsigned char, unsigned char, unsigned char)>(&fsprite_set_color)));
static lift_fn_register lift_reg_fsprite_set_opacity(0x3a90bcUL, reinterpret_cast<void *>(static_cast<void (*)(void *, unsigned char)>(&fsprite_set_opacity)));
static lift_fn_register lift_reg_fsprite_set_anchor_point(0x3a8f80UL, reinterpret_cast<void *>(static_cast<void (*)(void *, float, float)>(&fsprite_set_anchor_point)));
static lift_fn_register lift_reg_fsprite_set_tex_parameters(0x3a91a8UL, reinterpret_cast<void *>(static_cast<void (*)(void *, int, int, int, int)>(&fsprite_set_tex_parameters)));
static lift_fn_register lift_reg_fsprite_set_texture_rect(0x3a9230UL, reinterpret_cast<void *>(static_cast<void (*)(void *, float, float, float, float)>(&fsprite_set_texture_rect)));
static lift_fn_register lift_reg_fsprite_set_vertex_rect(0x3a929cUL, reinterpret_cast<void *>(static_cast<void (*)(void *, float, float, float, float)>(&fsprite_set_vertex_rect)));
