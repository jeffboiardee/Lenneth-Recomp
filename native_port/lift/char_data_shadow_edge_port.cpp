#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of FontCharManager::CHAR_DATA::setShadow(float, uint, int, bool) (ELF 0x3ccd40),
// setShadow(float) (0x3ccfa8), setEdge(float, uint, bool) (0x3ccfc4) and setEdge(float) (0x3cd2d4).
// Offsets come from analysis/text_decomp/. Color3B and Rect are written as raw fields: their
// constructors only store their arguments (checked in the disassembly).

bool valkyrie_battle_active();  // game_main.cpp: a battle runs

namespace {

void *vslot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + off);
}

void *field(const unsigned char *self, unsigned long off) {
    return *reinterpret_cast<void *const *>(self + off);
}

void set_field(unsigned char *self, unsigned long off, void *value) {
    *reinterpret_cast<void **>(self + off) = value;
}

float load_float(const unsigned char *self, unsigned long off) {
    float v;
    std::memcpy(&v, self + off, 4);
    return v;
}

void store_float(unsigned char *self, unsigned long off, float v) {
    std::memcpy(self + off, &v, 4);
}

unsigned int load_u32(const unsigned char *self, unsigned long off) {
    unsigned int v;
    std::memcpy(&v, self + off, 4);
    return v;
}

void store_u32(unsigned char *self, unsigned long off, unsigned int v) {
    std::memcpy(self + off, &v, 4);
}

void *main_texture(unsigned char *self) {
    void *const main = field(self, 0x10);
    return reinterpret_cast<void *>(lift_icall(vslot(main, 0x538), main));
}

// Creates a Sprite bound to tex, or returns nullptr after freeing a sprite that failed to take the texture.
void *create_child_sprite(void *tex) {
    void *sprite = operator_new__(0x4e0, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    if (sprite == nullptr) {
        return nullptr;
    }
    lift_fcall(0x714fa0UL, sprite);
    if ((lift_icall(vslot(sprite, 0x5b8), sprite, tex) & 1) == 0) {
        lift_icall(vslot(sprite, 8), sprite);
        return nullptr;
    }
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(sprite));
    return sprite;
}

void attach_child(unsigned char *self, void *child, int z) {
    void *const parent = field(self, 8);
    lift_icall(vslot(parent, 0x200), parent, child, z);
}

void configure_child(unsigned char *self, void *s, unsigned int color) {
    lift_icall(vslot(s, 0x160), s, 1UL);

    alignas(8) float rect[4];
    rect[0] = load_float(self, 0x78);
    rect[1] = load_float(self, 0x7c);
    rect[2] = load_float(self, 0x80);
    rect[3] = load_float(self, 0x84);
    lift_icall(vslot(s, 0x540), s, rect);

    const float x = load_float(self, 0x68) * load_float(self, 0x70);
    const float y = load_float(self, 0x6c) * load_float(self, 0x74);
    lift_icall(vslot(s, 0x90), s, x, y);

    const unsigned char rgb[3] = {
        static_cast<unsigned char>(color >> 16),
        static_cast<unsigned char>(color >> 8),
        static_cast<unsigned char>(color),
    };
    lift_icall(vslot(s, 0x4b0), s, rgb);
}

void char_data_set_shadow(unsigned char *self, float width, unsigned int color, int alpha, bool refresh_tex) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_FONTFX") != nullptr;
    if (trace) std::fprintf(stderr, "fontfx shadow %p code=%u width=%g color=%06x alpha=%d\n", (void *)self, load_u32(self, 0), width, color & 0xffffff, alpha);
    // Port change: the game's dark text shadow (0x180808 at full opacity, 2.5 px; "Who will use?" in battle) made
    // dark text look bold; it is drawn lighter.
    constexpr int kDarkShadowAlpha = 96;
    if ((color & 0xffffffu) == 0x180808u && alpha == 255) alpha = kDarkShadowAlpha;
    const bool forced = LIFT_DATA_PTR_BYTE(0xac31c8) != 0;
    const unsigned int stored = color | 0xff000000u;
    if (load_float(self, 0x90) == width && load_u32(self, 0x9c) == stored && !forced) {
        return;
    }
    store_float(self, 0x90, width);
    store_u32(self, 0x9c, stored);
    if (alpha >= 0) {
        self[0xb9] = static_cast<unsigned char>(alpha);
    }
    self[0xbc] = 1;

    void *shadow = field(self, 0x18);
    if (width == 0.0f) {
        if (shadow != nullptr) {
            lift_icall(vslot(shadow, 0x160), shadow, 0UL);
        }
        return;
    }

    void *const tex = main_texture(self);
    if (shadow == nullptr) {
        shadow = create_child_sprite(tex);
        if (shadow == nullptr) {
            set_field(self, 0x18, nullptr);
            return;
        }
        set_field(self, 0x18, shadow);
        attach_child(self, shadow, *reinterpret_cast<int *>(self + 0x64) - 2);
    } else if (refresh_tex && tex != reinterpret_cast<void *>(lift_icall(vslot(shadow, 0x538), shadow))) {
        lift_icall(vslot(shadow, 0x5b8), shadow, tex);
    }

    configure_child(self, shadow, color);
    const unsigned int product = static_cast<unsigned int>(self[0xb9]) * static_cast<unsigned int>(self[0xb8]);
    lift_icall(vslot(shadow, 0x480), shadow, static_cast<unsigned long>(product / 0xff));
}

void char_data_set_edge(unsigned char *self, float width, unsigned int color, bool refresh_tex) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_FONTFX") != nullptr;
    if (trace) std::fprintf(stderr, "fontfx edge %p code=%u width=%g color=%06x\n", (void *)self, load_u32(self, 0), width, color & 0xffffff);
    // Port change: battle label cards ("Who will use?" and the other banners) draw their black text with a black
    // 2 px edge, which made it look heavy; in battle that edge is a light gray instead.
    constexpr unsigned int kBattleLabelEdge = 0xa8a8a8u;
    if ((color & 0xffffffu) == 0u && width == 2.0f && valkyrie_battle_active()) {
        color = (color & 0xff000000u) | kBattleLabelEdge;
    }
    const bool forced = LIFT_DATA_PTR_BYTE(0xac31c8) != 0;
    const unsigned int stored = color | 0xff000000u;
    if (load_float(self, 0x94) == width && load_u32(self, 0xa0) == stored && !forced) {
        return;
    }
    store_u32(self, 0xa0, stored);
    store_float(self, 0x94, width);
    self[0xbc] = 1;

    if (width != 0.0f) {
        void *const tex = main_texture(self);
        for (unsigned long off = 0x20; off <= 0x58; off += 8) {
            void *s = field(self, off);
            if (s == nullptr) {
                s = create_child_sprite(tex);
                if (s == nullptr) {
                    set_field(self, off, nullptr);
                    continue;
                }
                set_field(self, off, s);
                attach_child(self, s, *reinterpret_cast<int *>(self + 0x64) - 2);
            } else if (refresh_tex && tex != reinterpret_cast<void *>(lift_icall(vslot(s, 0x538), s))) {
                lift_icall(vslot(s, 0x5b8), s, tex);
            }
            configure_child(self, s, color);
        }
        return;
    }

    for (unsigned long off = 0x20; off <= 0x58; off += 8) {
        if (void *s = field(self, off)) {
            lift_icall(vslot(s, 0x160), s, 0UL);
        }
    }
    lift_fcall(0x3cbd9cUL, self);
}

std::uint64_t char_data_set_shadow_entry(void *self, float width, unsigned int color, int alpha, bool refresh_tex) {
    char_data_set_shadow(static_cast<unsigned char *>(self), width, color, alpha, refresh_tex);
    return 0;
}

std::uint64_t char_data_set_shadow_width_entry(void *self, float width) {
    auto *p = static_cast<unsigned char *>(self);
    char_data_set_shadow(p, width, load_u32(p, 0x9c), -1, false);
    return 0;
}

std::uint64_t char_data_set_edge_entry(void *self, float width, unsigned int color, bool refresh_tex) {
    char_data_set_edge(static_cast<unsigned char *>(self), width, color, refresh_tex);
    return 0;
}

std::uint64_t char_data_set_edge_width_entry(void *self, float width) {
    auto *p = static_cast<unsigned char *>(self);
    char_data_set_edge(p, width, load_u32(p, 0xa0), false);
    return 0;
}

static lift_fn_register lift_reg_char_data_set_shadow(0x3ccd40UL, reinterpret_cast<void *>(&char_data_set_shadow_entry));
static lift_fn_register lift_reg_char_data_set_shadow_width(0x3ccfa8UL, reinterpret_cast<void *>(&char_data_set_shadow_width_entry));
static lift_fn_register lift_reg_char_data_set_edge(0x3ccfc4UL, reinterpret_cast<void *>(&char_data_set_edge_entry));
static lift_fn_register lift_reg_char_data_set_edge_width(0x3cd2d4UL, reinterpret_cast<void *>(&char_data_set_edge_width_entry));

}  // namespace
