#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AffineTransformConcat @ 0x8320c4

/* cocos2d_AffineTransformConcat(cocos2d::AffineTransform const&, cocos2d::AffineTransform const&)
    */

void __thiscall
cocos2d_AffineTransformConcat(cocos2d_Self *self,AffineTransform *param_1,AffineTransform *param_2)

{
  float *in_x8;
  float fVar1;
  float fVar2;
  undefined8 uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar8;
  undefined8 uVar7;
  float fVar9;
  float fVar10;
  undefined8 uVar11;
  
  fVar1 = *(float *)self;
  fVar2 = *(float *)(((unsigned char *)self) + 4);
  fVar9 = *(float *)(((unsigned char *)self) + 8);
  fVar10 = *(float *)(((unsigned char *)self) + 0xc);
  fVar4 = lift_f32lo(*(undefined8 *)param_1);
  fVar6 = lift_f32lo(*(undefined8 *)(((unsigned char *)param_1) + 8));
  uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x10);
  fVar5 = lift_f32hi((uint64_t)(*(undefined8 *)param_1));
  fVar8 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_1) + 8)));
  uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
  uVar7 = (decltype(uVar7))NEON_rev64(uVar11,4);
  *in_x8 = fVar1 * fVar4 + fVar2 * fVar6;
  in_x8[1] = fVar1 * fVar5 + fVar2 * fVar8;
  *(ulong *)(in_x8 + 2) = CONCAT44(fVar5 * fVar9 + fVar8 * fVar10,fVar4 * fVar9 + fVar6 * fVar10);
  *(ulong *)(in_x8 + 4) =
       CONCAT44(lift_f32hi((uint64_t)(uVar3)) +
                fVar8 * lift_f32hi((uint64_t)(uVar11)) + fVar5 * lift_f32hi((uint64_t)(uVar7)),
                lift_f32lo((uint64_t)(uVar3)) + fVar4 * lift_f32lo((uint64_t)(uVar11)) + fVar6 * lift_f32lo((uint64_t)(uVar7)));
  return;
}


static lift_fn_register lift_reg_cocos2d_AffineTransformConcat(0x7320c4UL, (void *)static_cast<void (*)(cocos2d_Self *, AffineTransform *, AffineTransform *)>(&cocos2d_AffineTransformConcat));
