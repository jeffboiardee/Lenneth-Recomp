#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x832254

/* cocos2d_Size_Size(cocos2d::Size const&) */

void __thiscall cocos2d_Size_Size__0x832254(Size *self,Size *param_1)

{
  *(undefined4 *)self = *(undefined4 *)param_1;
  *(undefined4 *)(((unsigned char *)self) + 4) = *(undefined4 *)(((unsigned char *)param_1) + 4);
  return;
}


static lift_fn_register lift_reg_cocos2d_Size_Size__0x832254(0x732254UL, reinterpret_cast<void *>(&cocos2d_Size_Size__0x832254));
