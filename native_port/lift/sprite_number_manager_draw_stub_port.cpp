#include "native_port/lift/fn_table.h"

// TEMPORARY: SpriteNumberManager::draw (ELF 0x3b119c) is a no-op so the frame loop can reach a pixel check. The real
// routine formats numbers through a stringstream and emits sprite quads with cocos2d Rect and Color3B. Replace it with a
// faithful port before any playability claim.

namespace {

void sprite_number_manager_draw_stub(void *) {}

lift_fn_register lift_reg_sprite_number_manager_draw_stub(0x3b119cUL, reinterpret_cast<void *>(&sprite_number_manager_draw_stub));

}  // namespace
