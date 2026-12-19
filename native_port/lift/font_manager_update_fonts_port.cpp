#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontManager::updateFontsTgtAlpha (ELF 0x3cfdc8). It calls LABEL_OBJECT::updateFontsTgtAlpha
// (ELF 0x3cf48c) on eleven embedded label objects. FontManager::drawUpdate (ELF 0x3cfdc4) tail-jumps here.

namespace {

constexpr unsigned long kLabelObjectUpdateFontsTgtAlpha = 0x3cf48c;

constexpr unsigned long kLabelOffsets[] = {
    0xc90, 0xd20, 0xdb0, 0xe40, 0xed0, 0xf60, 0xff0, 0x1080, 0x1110, 0x11a0, 0x1230,
};

}  // namespace

static void font_manager_update_fonts_tgt_alpha(void *self) {
    unsigned char *base = static_cast<unsigned char *>(self);
    for (unsigned long off : kLabelOffsets) {
        lift_fcall(kLabelObjectUpdateFontsTgtAlpha, base + off);
    }
}

static void font_manager_draw_update(void *self) {
    font_manager_update_fonts_tgt_alpha(self);
}

static lift_fn_register lift_reg_font_manager_update_fonts_tgt_alpha(0x3cfdc8UL, reinterpret_cast<void *>(&font_manager_update_fonts_tgt_alpha));
static lift_fn_register lift_reg_font_manager_draw_update(0x3cfdc4UL, reinterpret_cast<void *>(&font_manager_draw_update));
