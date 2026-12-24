#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Sprite::initWithTexture(Texture2D*) (ELF 0x714a2c), FontCharManager::CHAR_DATA::init
// (0x3cbfc0), initFont (0x3cc1a4) and setParentNode (0x3cc334). ChFontTable::addHeight (0x3b7a6c) and
// CHAR_DATA::setOrder (0x3cc564) are local helpers.
// Offsets come from the Ghidra decompiles at analysis/text_decomp/.
//
// initWithTexture skips the Texture2D::getContentSize call: its Size result is discarded in the original.
// The Rect it passes is copied from the zero rect at PTR_ZERO_00bbff08 (ELF 0xabff08).

void valkyrie_glyph_unblur(void *sprite);  // lift/camp_settings_menu_port.cpp

namespace {

std::uint16_t read_u16(const unsigned char *p, unsigned long off) {
    return *reinterpret_cast<const std::uint16_t *>(p + off);
}

void *vslot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + off);
}

float add_height(const unsigned char *entry, std::uint32_t font_type) {
    float bonus = 0.0f;
    if (font_type == 0) {
        switch (*reinterpret_cast<const std::uint32_t *>(entry)) {
            case 0x31:
            case 0x34:
            case 0x41:
            case 0x68:
            case 0x69:
            case 0x6a:
                bonus = 1.0f;
                break;
            case 0x4c:
                bonus = -1.0f;
                break;
            case 0x4d:
            case 0x4e:
            case 0x59:
                bonus = 0.2f;
                break;
            case 0x50:
                bonus = 0.4f;
                break;
            case 0x54:
            case 0x66:
                bonus = 0.5f;
                break;
            case 0x58:
                bonus = 0.52f;
                break;
            case 0x65:
                bonus = 0.1f;
                break;
            case 0x6d:
            case 0x6e:
                bonus = -0.5f;
                break;
            case 0x6f:
                bonus = 0.05f;
                break;
            default:
                break;
        }
    }
    const std::int16_t base = *reinterpret_cast<const std::int16_t *>(entry + 0x12);
    const float tail = base < 0 ? 0.0f : static_cast<float>(base);
    return bonus + tail;
}

std::uint64_t char_data_init_font(unsigned char *self, std::uint32_t code, std::uint32_t font_type) {
    if (code == 0) {
        return 0;
    }
    auto *entry = reinterpret_cast<unsigned char *>(lift_fcall(0x3b7270UL, code, font_type));
    if (entry == nullptr) {
        return 0;
    }
    if (entry == *reinterpret_cast<unsigned char **>(self)) {
        return 1;
    }

    *reinterpret_cast<unsigned char **>(self) = entry;
    auto *info = reinterpret_cast<unsigned char *>(lift_fcall(0x3b723cUL, font_type));
    const std::uint32_t entry_count = *reinterpret_cast<const std::uint32_t *>(entry + 4);

    const std::uint32_t cols = read_u16(info, 0xc) != 0 ? read_u16(info, 8) / read_u16(info, 0xc) : 0;
    const std::uint32_t rows = read_u16(info, 0xe) != 0 ? read_u16(info, 0xa) / read_u16(info, 0xe) : 0;
    const std::uint32_t per_page = rows * cols;
    if (per_page <= entry_count) {
        return 0;
    }

    const std::uint32_t page = per_page != 0 ? entry_count / per_page : 0;
    const std::uint32_t rem = entry_count - page * per_page;
    const std::uint32_t row = cols != 0 ? rem / cols : 0;
    const std::uint32_t col = rem - row * cols;

    *reinterpret_cast<std::uint32_t *>(self + 0x60) = code;
    *reinterpret_cast<std::uint32_t *>(self + 0xb4) = font_type;

    const bool outlined = (lift_fcall(0x3b6cd0UL, font_type) & 1) != 0 && code != 0x20 && code != 0x3000;
    const float shift = outlined ? 1.0f : 0.0f;

    const float pos_x = static_cast<float>(read_u16(entry, 8) + col * read_u16(info, 0xc));
    const float pos_y = static_cast<float>(read_u16(entry, 0xa) + row * read_u16(info, 0xe));
    const float tex_w = static_cast<float>(read_u16(entry, 0xc));
    const float tex_h = static_cast<float>(read_u16(entry, 0xe));
    const float base_y = static_cast<float>(read_u16(entry, 0xa));
    const float height = add_height(entry, font_type) + base_y;

    std::memcpy(self + 0x78, &pos_x, 4);
    std::memcpy(self + 0x7c, &pos_y, 4);
    std::memcpy(self + 0x80, &tex_w, 4);
    const float zero = 0.0f;
    std::memcpy(self + 0x88, &zero, 4);
    std::memcpy(self + 0x84, &tex_h, 4);
    std::memcpy(self + 0x8c, &height, 4);

    if (shift != 0.0f) {
        float v;
        std::memcpy(&v, self + 0x8c, 4);
        v -= shift;
        std::memcpy(self + 0x8c, &v, 4);
        for (unsigned long off : {0x78UL, 0x7cUL}) {
            std::memcpy(&v, self + off, 4);
            v -= shift;
            std::memcpy(self + off, &v, 4);
        }
        for (unsigned long off : {0x80UL, 0x84UL}) {
            std::memcpy(&v, self + off, 4);
            v += shift + shift;
            std::memcpy(self + off, &v, 4);
        }
        std::memcpy(&v, self + 0x88, 4);
        v -= shift;
        std::memcpy(self + 0x88, &v, 4);
    }
    return 1;
}

void attach_child(void *parent, void *child, int z) {
    lift_icall(vslot(child, 0x260), child);
    lift_icall(vslot(parent, 0x200), parent, child, z);
}

void char_data_set_parent_node(unsigned char *self, void *parent, int order) {
    void *const first = *reinterpret_cast<void **>(self + 0x10);
    if (first == nullptr || *reinterpret_cast<void **>(self + 8) == parent) {
        return;
    }
    if (order == INT32_MIN) {
        order = *reinterpret_cast<int *>(self + 0x64);
    }
    const int z = order != 0 ? order : 2;

    attach_child(parent, first, z);
    if (void *child = *reinterpret_cast<void **>(self + 0x18)) {
        attach_child(parent, child, z - 2);
    }
    const int z_rest = z - 1;
    for (unsigned long off = 0x20; off <= 0x58; off += 8) {
        if (void *child = *reinterpret_cast<void **>(self + off)) {
            attach_child(parent, child, z_rest);
        }
    }
    *reinterpret_cast<void **>(self + 8) = parent;
}

void reorder_child(void *child, int z) {
    if (child == nullptr || lift_icall(vslot(child, 0x250), child) == 0) {
        return;
    }
    void *parent = reinterpret_cast<void *>(lift_icall(vslot(child, 0x250), child));
    lift_icall(vslot(parent, 0x298), parent, child, z);
}

void char_data_set_order(unsigned char *self, int order) {
    const int z = order != 0 ? order : 2;
    const bool forced = LIFT_DATA_PTR_BYTE(0xac31c8) != 0;
    if (z == *reinterpret_cast<int *>(self + 0x64) && !forced) {
        return;
    }
    *reinterpret_cast<int *>(self + 0x64) = z;
    reorder_child(*reinterpret_cast<void **>(self + 0x10), z);
    reorder_child(*reinterpret_cast<void **>(self + 0x18), z - 2);
    for (unsigned long off = 0x20; off <= 0x58; off += 8) {
        reorder_child(*reinterpret_cast<void **>(self + off), z - 1);
    }
}

std::uint64_t char_data_init(unsigned char *self, std::uint32_t code, void *parent, int order,
                             std::uint32_t font_type) {
    void *const tex = reinterpret_cast<void *>(lift_fcall(0x3b7224UL, font_type));
    // A pooled glyph sprite that one of our labels blurred gets its own shader back (lift/camp_settings_menu_port.cpp).
    if (void *reused = *reinterpret_cast<void **>(self + 0x10)) valkyrie_glyph_unblur(reused);
    if (*reinterpret_cast<void **>(self + 0x10) == nullptr) {
        void *sprite = operator_new__(0x4e0, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
        bool ok = false;
        if (sprite != nullptr) {
            lift_fcall(0x714fa0UL, sprite);
            ok = (lift_icall(vslot(sprite, 0x5b8), sprite, tex) & 1) != 0;
            if (!ok) {
                lift_icall(vslot(sprite, 8), sprite);
            }
        }
        if (!ok) {
            *reinterpret_cast<void **>(self + 0x10) = nullptr;
            return 0;
        }
        *reinterpret_cast<void **>(self + 0x10) = sprite;
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(sprite));
    }

    if (char_data_init_font(self, code, font_type) == 0) {
        return 0;
    }
    std::memcpy(self + 0x68, &LIFT_DATA_AT(0x8e8b80), 8);
    std::memcpy(self + 0x70, &LIFT_DATA_AT(0x8e8b88), 8);

    const int z = order != 0 ? order : 2;
    alignas(8) float rect[4];
    std::memcpy(&rect[0], self + 0x78, 4);
    std::memcpy(&rect[1], self + 0x7c, 4);
    std::memcpy(&rect[2], self + 0x80, 4);
    std::memcpy(&rect[3], self + 0x84, 4);

    void *const sprite = *reinterpret_cast<void **>(self + 0x10);
    lift_icall(vslot(sprite, 0x540), sprite, rect);
    lift_icall(vslot(sprite, 0x160), sprite, 1UL);

    if (parent != nullptr) {
        void *const cur = *reinterpret_cast<void **>(self + 8);
        if (cur == nullptr) {
            lift_icall(vslot(parent, 0x200), parent, sprite, z);
            *reinterpret_cast<void **>(self + 8) = parent;
        } else if (cur == parent) {
            if (*reinterpret_cast<int *>(self + 0x64) != z) {
                char_data_set_order(self, z);
            }
        } else {
            char_data_set_parent_node(self, parent, z);
            *reinterpret_cast<void **>(self + 8) = parent;
        }
    }
    *reinterpret_cast<int *>(self + 0x64) = z;
    *reinterpret_cast<std::uint16_t *>(self + 0xba) = 0x11e;
    return 1;
}

std::uint64_t char_data_init_entry(void *self, std::uint32_t code, void *parent, int order,
                                   std::uint32_t font_type) {
    return char_data_init(static_cast<unsigned char *>(self), code, parent, order, font_type);
}

std::uint64_t char_data_init_font_entry(void *self, std::uint32_t code, std::uint32_t font_type) {
    return char_data_init_font(static_cast<unsigned char *>(self), code, font_type);
}

std::uint64_t char_data_set_parent_node_entry(void *self, void *parent, int order) {
    char_data_set_parent_node(static_cast<unsigned char *>(self), parent, order);
    return 0;
}

static lift_fn_register lift_reg_char_data_init_font(0x3cc1a4UL, reinterpret_cast<void *>(&char_data_init_font_entry));
static lift_fn_register lift_reg_char_data_set_parent_node(0x3cc334UL, reinterpret_cast<void *>(&char_data_set_parent_node_entry));
static lift_fn_register lift_reg_char_data_init(0x3cbfc0UL, reinterpret_cast<void *>(&char_data_init_entry));

}  // namespace
