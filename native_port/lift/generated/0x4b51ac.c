#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScrollBarMoveVal @ 0x4b51ac

/* ScrollModule_getScrollBarMoveVal(float, float) */

float __thiscall ScrollModule_getScrollBarMoveVal(ScrollModule *self,float param_1,float param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar2 = *(float *)(((unsigned char *)self) + 200) * 0.9 * 0.5;
  fVar1 = *(float *)(((unsigned char *)self) + 0xc0) + fVar2;
  fVar2 = *(float *)(((unsigned char *)self) + 0xc0) - fVar2;
  fVar3 = fVar1;
  if ((param_2 <= fVar1) && (fVar3 = param_2, param_2 < fVar2)) {
    fVar3 = fVar2;
  }
  return *(float *)(((unsigned char *)self) + 0xac) * (1.0 - (fVar3 - fVar2) / (fVar1 - fVar2)) -
         *(float *)(((unsigned char *)self) + 0xa8);
}


static lift_fn_register lift_reg_ScrollModule_getScrollBarMoveVal(0x3b51acUL, (void *)static_cast<float (*)(ScrollModule *, float, float)>(&ScrollModule_getScrollBarMoveVal));
