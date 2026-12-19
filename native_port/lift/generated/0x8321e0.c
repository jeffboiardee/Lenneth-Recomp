#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AffineTransformInvert @ 0x8321e0

/* cocos2d_AffineTransformInvert(cocos2d::AffineTransform const&) */

void __thiscall cocos2d_AffineTransformInvert(cocos2d_Self *self,AffineTransform *param_1)

{
  float *in_x8;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar1 = *(float *)(((unsigned char *)self) + 8);
  fVar2 = *(float *)(((unsigned char *)self) + 0xc);
  fVar3 = *(float *)self;
  fVar4 = *(float *)(((unsigned char *)self) + 4);
  fVar5 = *(float *)(((unsigned char *)self) + 0x10);
  fVar6 = *(float *)(((unsigned char *)self) + 0x14);
  fVar7 = 1.0 / (fVar3 * fVar2 - fVar4 * fVar1);
  *in_x8 = fVar2 * fVar7;
  in_x8[1] = fVar4 * -fVar7;
  in_x8[2] = fVar1 * -fVar7;
  in_x8[3] = fVar3 * fVar7;
  in_x8[4] = fVar7 * (fVar1 * fVar6 - fVar2 * fVar5);
  in_x8[5] = fVar7 * (fVar4 * fVar5 - fVar3 * fVar6);
  return;
}


static lift_fn_register lift_reg_cocos2d_AffineTransformInvert(0x7321e0UL, (void *)static_cast<void (*)(cocos2d_Self *, AffineTransform *)>(&cocos2d_AffineTransformInvert));
