#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBlendFunc @ 0x40ae64

/* cocos2d_Sprite_getBlendFunc() const */

Sprite * __thiscall cocos2d_Sprite_getBlendFunc(Sprite *self)

{
  return (Sprite *)(((unsigned char *)self) + 0x324);
}


static lift_fn_register lift_reg_cocos2d_Sprite_getBlendFunc(0x30ae64UL, (void *)static_cast<Sprite * (*)(Sprite *)>(&cocos2d_Sprite_getBlendFunc));
