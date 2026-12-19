#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontManager::drawClean (ELF 0x3cfd40). It calls LABEL_OBJECT::drawClean (ELF 0x3ce4c4) on eleven
// embedded label objects. LABEL_OBJECT::drawClean is reached through lift_fcall, so it is not ported yet.

namespace {

constexpr unsigned long kLabelObjectDrawClean = 0x3ce4c4;

constexpr unsigned long kLabelOffsets[] = {
    0xc90, 0xd20, 0xdb0, 0xe40, 0xed0, 0xf60, 0xff0, 0x1080, 0x1110, 0x11a0, 0x1230,
};

}  // namespace

static void font_manager_draw_clean(void *self) {
    unsigned char *base = static_cast<unsigned char *>(self);
    for (unsigned long off : kLabelOffsets) {
        lift_fcall(kLabelObjectDrawClean, base + off);
    }
}

static lift_fn_register lift_reg_font_manager_draw_clean(0x3cfd40UL, reinterpret_cast<void *>(&font_manager_draw_clean));
