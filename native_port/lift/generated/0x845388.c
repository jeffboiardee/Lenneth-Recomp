#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00845388 @ 0x845388

int FUN_00845388(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5) LIFT_C_LABEL("FUN_00845388");
int FUN_00845388(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = *param_2;
  fVar3 = *param_1;
  fVar2 = *param_3;
  if (fVar3 <= fVar4) {
    if (fVar4 <= fVar2) {
      iVar1 = 0;
    }
    else {
      *param_2 = fVar2;
      *param_3 = fVar4;
      fVar2 = *param_1;
      if (fVar2 <= *param_2) {
        iVar1 = 1;
        fVar2 = fVar4;
      }
      else {
        *param_1 = *param_2;
        *param_2 = fVar2;
        iVar1 = 2;
        fVar2 = *param_3;
      }
    }
  }
  else {
    if (fVar4 <= fVar2) {
      *param_1 = fVar4;
      *param_2 = fVar3;
      fVar2 = *param_3;
      if (fVar3 <= fVar2) {
        iVar1 = 1;
        goto LAB_00845428;
      }
      iVar1 = 2;
      *param_2 = fVar2;
      *param_3 = fVar3;
    }
    else {
      *param_1 = fVar2;
      *param_3 = fVar3;
      iVar1 = 1;
    }
    fVar2 = fVar3;
  }
LAB_00845428:
  if (*param_4 < fVar2) {
    *param_3 = *param_4;
    *param_4 = fVar2;
    fVar2 = *param_2;
    if (fVar2 <= *param_3) {
      iVar1 = iVar1 + 1;
    }
    else {
      *param_2 = *param_3;
      *param_3 = fVar2;
      fVar2 = *param_1;
      if (fVar2 <= *param_2) {
        iVar1 = iVar1 + 2;
      }
      else {
        iVar1 = iVar1 + 3;
        *param_1 = *param_2;
        *param_2 = fVar2;
      }
    }
  }
  fVar2 = *param_4;
  if (*param_5 < fVar2) {
    *param_4 = *param_5;
    *param_5 = fVar2;
    fVar2 = *param_3;
    if (fVar2 <= *param_4) {
      return iVar1 + 1;
    }
    *param_3 = *param_4;
    *param_4 = fVar2;
    fVar2 = *param_2;
    if (fVar2 <= *param_3) {
      return iVar1 + 2;
    }
    *param_2 = *param_3;
    *param_3 = fVar2;
    fVar2 = *param_1;
    if (fVar2 <= *param_2) {
      return iVar1 + 3;
    }
    iVar1 = iVar1 + 4;
    *param_1 = *param_2;
    *param_2 = fVar2;
  }
  return iVar1;
}


static lift_fn_register lift_reg_FUN_00845388(0x745388UL, (void *)static_cast<int (*)(float *, float *, float *, float *, float *)>(&FUN_00845388));
