#include "native_port/lift/fn_table.h"

// SpriteNumberManager::SpriteNumberManager() (ELF 0x3b0c20) is a bare `ret` in the binary, so the port does nothing.

namespace {

void sprite_number_manager_ctor(void *) {}

lift_fn_register lift_reg_sprite_number_manager_ctor(0x3b0c20UL, reinterpret_cast<void *>(&sprite_number_manager_ctor));

}  // namespace
