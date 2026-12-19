#include "native_port/lift/fn_table.h"

// FontManager::drawInit (ELF 0x3cfdc0) is a bare ret in the original binary, so this port does nothing.
namespace {

void font_manager_draw_init() {}

}  // namespace

static lift_fn_register lift_reg_font_manager_draw_init(0x3cfdc0UL, reinterpret_cast<void *>(&font_manager_draw_init));
