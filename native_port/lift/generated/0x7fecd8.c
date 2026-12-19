#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_fminnm(...);
// updateRotation3D @ 0x7fecd8

/* cocos2d_Node_updateRotation3D() */

void __thiscall cocos2d_Node_updateRotation3D(Node *self)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar5 = *(float *)(((unsigned char *)self) + 0x24);
  fVar6 = *(float *)(((unsigned char *)self) + 0x28);
  fVar7 = *(float *)(((unsigned char *)self) + 0x1c);
  fVar8 = *(float *)(((unsigned char *)self) + 0x20);
  fVar1 = fVar8 * fVar5 + fVar7 * fVar6;
  fVar3 = fVar7 * fVar7 + fVar8 * fVar8;
  fVar3 = atan2f(fVar1 + fVar1,1.0 - (fVar3 + fVar3));
  fVar2 = fVar8 * fVar6 - fVar7 * fVar5;
  fVar2 = fVar2 + fVar2;
  fVar4 = (float)NEON_fminnm(fVar2,0x3f800000);
  fVar1 = -1.0;
  if (-1.0 <= fVar2) {
    fVar1 = fVar4;
  }
  fVar1 = asinf(fVar1);
  fVar2 = fVar7 * fVar8 + fVar5 * fVar6;
  fVar4 = fVar8 * fVar8 + fVar5 * fVar5;
  fVar2 = atan2f(fVar2 + fVar2,1.0 - (fVar4 + fVar4));
  *(float *)(((unsigned char *)self) + 0xc) = fVar3 * 57.29578;
  *(float *)(((unsigned char *)self) + 0x10) = fVar1 * 57.29578;
  *(float *)(((unsigned char *)self) + 0x14) = fVar2 * -57.29578;
  *(float *)(((unsigned char *)self) + 0x18) = fVar2 * -57.29578;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_updateRotation3D(0x6fecd8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_updateRotation3D));
