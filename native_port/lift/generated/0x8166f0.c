#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isFlippedY @ 0x8166f0

/* cocos2d_Sprite_isFlippedY() const */

unsigned long __thiscall cocos2d_Sprite_isFlippedY(Sprite *self)

{
  return ((unsigned char *)self)[0x4b2];
}


static lift_fn_register lift_reg_cocos2d_Sprite_isFlippedY(0x7166f0UL, (void *)static_cast<unsigned long (*)(Sprite *)>(&cocos2d_Sprite_isFlippedY));
