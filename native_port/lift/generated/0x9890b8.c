#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_00986bac(...) LIFT_C_LABEL("FUN_00986bac");
// FUN_009890b8 @ 0x9890b8

undefined8 FUN_009890b8(long *param_1) LIFT_C_LABEL("FUN_009890b8");
undefined8 FUN_009890b8(long *param_1)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  iVar2 = *(int *)((long)param_1 + 0x23c);
  if (iVar2 == 0) {
    iVar2 = FUN_00986bac();
    if (iVar2 == 0) {
      return 0;
    }
    iVar2 = *(int *)((long)param_1 + 0x23c);
  }
  iVar1 = *(int *)(param_1[0x4d] + 0x20);
  if (iVar1 + 0xd0 == iVar2) {
    lVar3 = *param_1;
    *(int *)(lVar3 + 0x2c) = iVar1;
    *(undefined4 *)(lVar3 + 0x28) = 100;
    lift_icall((void *)(*param_1 + 8), param_1,3);
    *(undefined4 *)((long)param_1 + 0x23c) = 0;
  }
  else {
    iVar2 = lift_icall((void *)(param_1[5] + 0x28), param_1,iVar1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  *(uint *)(param_1[0x4d] + 0x20) = *(int *)(param_1[0x4d] + 0x20) + 1U & 7;
  return 1;
}


static lift_fn_register lift_reg_FUN_009890b8(0x8890b8UL, (void *)static_cast<undefined8 (*)(long *)>(&FUN_009890b8));
