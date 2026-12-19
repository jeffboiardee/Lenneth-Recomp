#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0084949c @ 0x84949c

int FUN_0084949c(long *param_1,long *param_2,long *param_3,long *param_4) LIFT_C_LABEL("FUN_0084949c");
int FUN_0084949c(long *param_1,long *param_2,long *param_3,long *param_4)

{
  int iVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  
  lVar4 = *param_2;
  lVar3 = *param_1;
  lVar2 = *param_3;
  iVar1 = *(int *)(lVar4 + 100);
  if (iVar1 < *(int *)(lVar3 + 100)) {
    if (*(int *)(lVar2 + 100) < iVar1) {
      *param_1 = lVar2;
      *param_3 = lVar3;
      iVar1 = 1;
    }
    else {
      *param_1 = lVar4;
      *param_2 = lVar3;
      lVar2 = *param_3;
      if (*(int *)(lVar3 + 100) <= *(int *)(lVar2 + 100)) {
        iVar1 = 1;
        goto LAB_00849558;
      }
      iVar1 = 2;
      *param_2 = lVar2;
      *param_3 = lVar3;
    }
    lVar2 = lVar3;
  }
  else if (*(int *)(lVar2 + 100) < iVar1) {
    *param_2 = lVar2;
    *param_3 = lVar4;
    lVar2 = *param_1;
    if (*(int *)(*param_2 + 100) < *(int *)(lVar2 + 100)) {
      *param_1 = *param_2;
      *param_2 = lVar2;
      iVar1 = 2;
      lVar2 = *param_3;
    }
    else {
      iVar1 = 1;
      lVar2 = lVar4;
    }
  }
  else {
    iVar1 = 0;
  }
LAB_00849558:
  if (*(int *)(*param_4 + 100) < *(int *)(lVar2 + 100)) {
    *param_3 = *param_4;
    *param_4 = lVar2;
    lVar2 = *param_2;
    if (*(int *)(lVar2 + 100) <= *(int *)(*param_3 + 100)) {
      return iVar1 + 1;
    }
    *param_2 = *param_3;
    *param_3 = lVar2;
    lVar2 = *param_1;
    if (*(int *)(lVar2 + 100) <= *(int *)(*param_2 + 100)) {
      return iVar1 + 2;
    }
    iVar1 = iVar1 + 3;
    *param_1 = *param_2;
    *param_2 = lVar2;
  }
  return iVar1;
}


static lift_fn_register lift_reg_FUN_0084949c(0x74949cUL, (void *)static_cast<int (*)(long *, long *, long *, long *)>(&FUN_0084949c));
