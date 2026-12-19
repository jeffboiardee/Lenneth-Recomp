#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x83224c

/* cocos2d_Size_Size(float, float) */

void __thiscall cocos2d_Size_Size(Size *self,float param_1,float param_2)

{
  *(float *)self = param_1;
  *(float *)(((unsigned char *)self) + 4) = param_2;
  return;
}


static lift_fn_register lift_reg_cocos2d_Size_Size_ff(0x73224cUL, (void *)static_cast<void (*)(Size *, float, float)>(&cocos2d_Size_Size));
