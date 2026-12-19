#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transformVec4 @ 0x8d48b8

/* cocos2d_MathUtil_transformVec4(float const*, float, float, float, float, float*) */

void cocos2d_MathUtil_transformVec4(float *param_1,float param_2,float param_3,float param_4,float param_5,
               float *param_6)

{
  long lVar1;
  long lVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  lVar1 = tpidr_el0;
  lVar2 = *(long *)(lVar1 + 0x28);
  fVar3 = param_1[1];
  fVar4 = param_1[2];
  fVar5 = param_1[5];
  fVar6 = param_1[6];
  fVar7 = param_1[9];
  fVar8 = param_1[10];
  fVar9 = param_1[0xd];
  fVar10 = param_1[0xe];
  *param_6 = *param_1 * param_2 + param_1[4] * param_3 + param_1[8] * param_4 +
             param_1[0xc] * param_5;
  param_6[1] = fVar3 * param_2 + fVar5 * param_3 + fVar7 * param_4 + fVar9 * param_5;
  param_6[2] = fVar4 * param_2 + fVar6 * param_3 + fVar8 * param_4 + fVar10 * param_5;
  if (*(long *)(lVar1 + 0x28) != lVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_MathUtil_transformVec4(0x7d48b8UL, (void *)static_cast<void (*)(float *, float, float, float, float, float *)>(&cocos2d_MathUtil_transformVec4));
