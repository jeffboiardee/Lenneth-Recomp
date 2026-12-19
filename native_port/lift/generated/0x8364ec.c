#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// normalize @ 0x8364ec

/* cocos2d_Vec3_normalize() */

void __thiscall cocos2d_Vec3_normalize(Vec3 *self)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = *(float *)self;
  fVar2 = *(float *)(((unsigned char *)self) + 4);
  fVar3 = *(float *)(((unsigned char *)self) + 8);
  fVar4 = fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3;
  if ((fVar4 != 1.0) && (fVar4 = SQRT(fVar4), 2e-37 <= fVar4)) {
    fVar4 = 1.0 / fVar4;
    *(float *)self = fVar1 * fVar4;
    *(float *)(((unsigned char *)self) + 4) = fVar2 * fVar4;
    *(float *)(((unsigned char *)self) + 8) = fVar3 * fVar4;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Vec3_normalize(0x7364ecUL, (void *)static_cast<void (*)(Vec3 *)>(&cocos2d_Vec3_normalize));
