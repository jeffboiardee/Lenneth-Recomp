#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

// Hand ports of FontCharResource::getFontTexture (ELF 0x3b7224) and searchChFontTable (ELF 0x3b7270).
// Table layout: each DAT_00c24138 entry is a pointer to a table with a count at +4 and 0x14-byte entries from +0x14,
// keyed by their first uint32.

#define DAT_00c24138 LIFT_DATA_AT(0xb24138)
#define DAT_00c24188 LIFT_DATA_AT(0xb24188)

namespace {

std::uint64_t font_char_resource_get_font_texture(std::uint32_t idx) {
    const std::uint32_t slot = idx < 10 ? idx : 0;
    return reinterpret_cast<std::uint64_t *>(&DAT_00c24188)[slot];
}

std::uint64_t font_char_resource_search_table(std::uint32_t code, std::uint32_t font_type) {
    const std::uint32_t table_idx = font_type < 10 ? font_type : 0;
    const std::uint32_t key = code < 0x21 ? 0x20 : code;
    auto *table = reinterpret_cast<unsigned char *>(reinterpret_cast<std::uint64_t *>(&DAT_00c24138)[table_idx]);
    std::uint32_t count = *reinterpret_cast<std::uint32_t *>(table + 4);
    const std::uint32_t wanted = key != 0x30fb ? key : 0x2e;

    if (count != 0) {
        std::uint32_t lo = 0;
        do {
            std::uint32_t mid = (count + lo - 1) >> 1;
            std::uint32_t *entry = reinterpret_cast<std::uint32_t *>(table + 0x14 + static_cast<std::uint64_t>(mid) * 0x14);
            std::uint32_t entry_key = *entry;
            if (entry_key <= wanted) {
                if (wanted <= entry_key) {
                    return reinterpret_cast<std::uint64_t>(entry);
                }
                lo = mid + 1;
                mid = count;
            }
            count = mid;
        } while (lo < count);
    }
    return 0;
}

static lift_fn_register lift_reg_get_font_texture(0x3b7224UL, reinterpret_cast<void *>(&font_char_resource_get_font_texture));
static lift_fn_register lift_reg_search_table(0x3b7270UL, reinterpret_cast<void *>(&font_char_resource_search_table));

}  // namespace
