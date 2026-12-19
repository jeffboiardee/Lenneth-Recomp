#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4F @ 0x860344

/* cocos2d_Color4F_Color4F(float, float, float, float) */

void __thiscall
cocos2d_Color4F_Color4F(Color4F *self,float param_1,float param_2,float param_3,float param_4)

{
  *(float *)self = param_1;
  *(float *)(((unsigned char *)self) + 4) = param_2;
  *(float *)(((unsigned char *)self) + 8) = param_3;
  *(float *)(((unsigned char *)self) + 0xc) = param_4;
  return;
}


static lift_fn_register lift_reg_cocos2d_Color4F_Color4F_ffff(0x760344UL, (void *)static_cast<void (*)(Color4F *, float, float, float, float)>(&cocos2d_Color4F_Color4F));
