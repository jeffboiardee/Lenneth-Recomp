#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of FontCharResource::isFontTypeGenTool (ELF 0x3b6cd0), FontCharResource::getChFontTableInfo (0x3b723c),
// and FontCharManager::CHAR_DATA::setScale (0x3cc964) and setSize (0x3cc904). Offsets come from the Ghidra decompiles
// at analysis/text_decomp/. isFontTypeGenTool is a bit test on the constant 0x349 (disassembly confirmed).

#define DAT_00c24138 LIFT_DATA_AT(0xb24138)

namespace {

std::uint64_t font_type_gen_tool(std::uint32_t type) {
    return (0x349ULL >> (type & 63)) & 1;
}

void *ch_font_table_info(std::uint32_t type) {
    const std::uint32_t idx = type < 10 ? type : 0;
    return reinterpret_cast<void *>(reinterpret_cast<std::uint64_t *>(&DAT_00c24138)[idx]);
}

void char_data_set_scale(unsigned char *self, float sx, float sy) {
    void *const sprite = *reinterpret_cast<void **>(self + 0x10);
    if (sprite == nullptr) {
        return;
    }

    const std::uint32_t font_type = *reinterpret_cast<std::uint32_t *>(self + 0xb4);
    if (font_type_gen_tool(font_type) & 1) {
        auto *info = static_cast<unsigned char *>(ch_font_table_info(font_type));
        std::uint16_t w = *reinterpret_cast<std::uint16_t *>(info + 0x10);
        if (w == 0) {
            w = *reinterpret_cast<std::uint16_t *>(info + 0xc);
        }
        std::uint16_t h = *reinterpret_cast<std::uint16_t *>(info + 0x12);
        if (h == 0) {
            h = *reinterpret_cast<std::uint16_t *>(info + 0xe);
        }
        sx = (static_cast<float>(w) / (static_cast<float>(w) + 1.0f)) * sx;
        sy = (static_cast<float>(h) / (static_cast<float>(h) + 1.0f)) * sy;
    }

    float cur_x;
    float cur_y;
    std::memcpy(&cur_x, self + 0x68, sizeof cur_x);
    std::memcpy(&cur_y, self + 0x6c, sizeof cur_y);
    if (sx != cur_x || sy != cur_y || LIFT_DATA_PTR_BYTE(0xac31c8) != 0) {
        std::memcpy(self + 0x68, &sx, sizeof sx);
        std::memcpy(self + 0x6c, &sy, sizeof sy);
        float fx;
        float fy;
        float ex;
        float ey;
        std::memcpy(&ex, self + 0x70, sizeof ex);
        std::memcpy(&ey, self + 0x74, sizeof ey);
        fx = sx * ex;
        fy = sy * ey;

        lift_icall(static_cast<char *>(*reinterpret_cast<void **>(sprite)) + 0x90, sprite, fx, fy);
        for (std::size_t off = 0x18; off <= 0x58; off += 0x8) {
            void *child = *reinterpret_cast<void **>(self + off);
            if (child != nullptr) {
                lift_icall(static_cast<char *>(*reinterpret_cast<void **>(child)) + 0x90, child, fx, fy);
            }
        }
        self[0xbc] = 1;
    }
}

void char_data_set_size(unsigned char *self, float width, float height) {
    const std::uint32_t font_type = *reinterpret_cast<std::uint32_t *>(self + 0xb4);
    auto *info = static_cast<unsigned char *>(ch_font_table_info(font_type));
    std::uint16_t w = *reinterpret_cast<std::uint16_t *>(info + 0x10);
    if (w == 0) {
        w = *reinterpret_cast<std::uint16_t *>(info + 0xc);
    }
    std::uint16_t h = *reinterpret_cast<std::uint16_t *>(info + 0x12);
    if (h == 0) {
        h = *reinterpret_cast<std::uint16_t *>(info + 0xe);
    }
    char_data_set_scale(self, width / static_cast<float>(w), height / static_cast<float>(h));
}

std::uint64_t font_char_resource_is_gen_tool(std::uint32_t type) {
    return font_type_gen_tool(type);
}

std::uint64_t font_char_resource_table_info(std::uint32_t type) {
    return reinterpret_cast<std::uint64_t>(ch_font_table_info(type));
}

std::uint64_t char_data_set_scale_entry(void *self, float sx, float sy) {
    char_data_set_scale(static_cast<unsigned char *>(self), sx, sy);
    return 0;
}

std::uint64_t char_data_set_size_entry(void *self, float width, float height) {
    char_data_set_size(static_cast<unsigned char *>(self), width, height);
    return 0;
}

static lift_fn_register lift_reg_font_type_gen_tool(0x3b6cd0UL, reinterpret_cast<void *>(&font_char_resource_is_gen_tool));
static lift_fn_register lift_reg_table_info(0x3b723cUL, reinterpret_cast<void *>(&font_char_resource_table_info));
static lift_fn_register lift_reg_char_data_set_scale(0x3cc964UL, reinterpret_cast<void *>(&char_data_set_scale_entry));
static lift_fn_register lift_reg_char_data_set_size(0x3cc904UL, reinterpret_cast<void *>(&char_data_set_size_entry));

}  // namespace
