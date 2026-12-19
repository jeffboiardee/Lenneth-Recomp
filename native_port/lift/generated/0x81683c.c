#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isOpacityModifyRGB @ 0x81683c

/* cocos2d_Sprite_isOpacityModifyRGB() const */

unsigned long __thiscall cocos2d_Sprite_isOpacityModifyRGB(Sprite *self)

{
  return ((unsigned char *)self)[0x4b0];
}


static lift_fn_register lift_reg_cocos2d_Sprite_isOpacityModifyRGB(0x71683cUL, (void *)static_cast<unsigned long (*)(Sprite *)>(&cocos2d_Sprite_isOpacityModifyRGB));
