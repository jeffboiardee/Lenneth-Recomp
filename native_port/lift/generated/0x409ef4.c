#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// parcentValRot @ 0x409ef4

/* ss_Player_parcentValRot(float, float, float) */

float ss_Player_parcentValRot(float param_1,float param_2,float param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  float fVar5;
  
  iVar1 = (int)(param_1 * 10.0) % 0xe10;
  iVar2 = (int)(param_2 * 10.0) % 0xe10;
  iVar4 = iVar1 + 0xe10;
  if (-1 < iVar1) {
    iVar4 = iVar1;
  }
  iVar1 = iVar2 + 0xe10;
  if (-1 < iVar2) {
    iVar1 = iVar2;
  }
  iVar3 = iVar4 - iVar1;
  iVar2 = iVar3 + 0xe10;
  if (-1 < iVar3) {
    iVar2 = iVar3;
  }
  if (iVar2 != 0) {
    if (iVar2 < 0x709) {
      fVar5 = (float)iVar2 * param_3 + (float)iVar1;
    }
    else {
      fVar5 = (float)iVar1 - (float)(0xe10 - iVar2) * param_3;
    }
    iVar4 = (int)fVar5;
  }
  return (float)iVar4 / 10.0;
}


static lift_fn_register lift_reg_ss_Player_parcentValRot(0x309ef4UL, (void *)static_cast<float (*)(float, float, float)>(&ss_Player_parcentValRot));
