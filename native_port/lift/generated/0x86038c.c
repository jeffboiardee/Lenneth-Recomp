#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4F @ 0x86038c

/* cocos2d_Color4F_Color4F(cocos2d::Color4B const&) */

void __thiscall cocos2d_Color4F_Color4F(Color4F *self,Color4B *param_1)

{
  float fVar1;
  
  fVar1 = (float)NEON_ucvtf((uint)(byte)*(byte *)param_1);
  *(float *)self = fVar1 / 255.0;
  fVar1 = (float)NEON_ucvtf((uint)(byte)((unsigned char *)param_1)[1]);
  *(float *)(((unsigned char *)self) + 4) = fVar1 / 255.0;
  fVar1 = (float)NEON_ucvtf((uint)(byte)((unsigned char *)param_1)[2]);
  *(float *)(((unsigned char *)self) + 8) = fVar1 / 255.0;
  fVar1 = (float)NEON_ucvtf((uint)(byte)((unsigned char *)param_1)[3]);
  *(float *)(((unsigned char *)self) + 0xc) = fVar1 / 255.0;
  return;
}

static lift_fn_register lift_reg_cocos2d_Color4F_Color4F_76038c(0x76038cUL, (void *)static_cast<void (*)(Color4F *, Color4B *)>(&cocos2d_Color4F_Color4F));
