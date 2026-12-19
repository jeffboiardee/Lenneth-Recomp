#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlendFunc @ 0x40ae54

/* cocos2d_Sprite_setBlendFunc(cocos2d::BlendFunc const&) */

void __thiscall cocos2d_Sprite_setBlendFunc(Sprite *self,BlendFunc *param_1)

{
  *(undefined8 *)(((unsigned char *)self) + 0x324) = *(undefined8 *)param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setBlendFunc(0x30ae54UL, (void *)static_cast<void (*)(Sprite *, BlendFunc *)>(&cocos2d_Sprite_setBlendFunc));
