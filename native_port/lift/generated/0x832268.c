#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x832268

/* cocos2d_Size_Size(cocos2d::Vec2 const&) */

void __thiscall cocos2d_Size_Size__0x832268(Size *self,Vec2 *param_1)

{
  *(undefined4 *)self = *(undefined4 *)param_1;
  *(undefined4 *)(((unsigned char *)self) + 4) = *(undefined4 *)(((unsigned char *)param_1) + 4);
  return;
}


static lift_fn_register lift_reg_cocos2d_Size_Size__0x832268(0x732268UL, reinterpret_cast<void *>(&cocos2d_Size_Size__0x832268));
