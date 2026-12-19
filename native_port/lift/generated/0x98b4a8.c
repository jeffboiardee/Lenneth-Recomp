#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b4a8 @ 0x98b4a8

void FUN_0098b4a8(long param_1,undefined8 param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6,int param_7) LIFT_C_LABEL("FUN_0098b4a8");
void FUN_0098b4a8(long param_1,undefined8 param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6,int param_7)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  uint uVar4;
  undefined8 uStack_10;
  undefined8 uStack_8;
  
  lVar3 = *(long *)(param_1 + 0x280);
  if (*(int *)(lVar3 + 0x48) != 0) {
    jcopy_sample_rows((long)(lVar3 + 0x40),0,(long)(param_5 + (ulong)*param_6 * 8),0,1,*(undefined4 *)(lVar3 + 0x4c)
                     );
    uVar4 = *param_6;
    *(undefined4 *)(lVar3 + 0x48) = 0;
    *param_6 = uVar4 + 1;
    *(int *)(lVar3 + 0x50) = *(int *)(lVar3 + 0x50) + -1;
    goto LAB_0098b580;
  }
  uVar4 = *(uint *)(lVar3 + 0x50);
  uVar1 = *param_6;
  if (uVar4 < 2) {
    if (param_7 - uVar1 < uVar4) {
      uVar4 = 0;
    }
LAB_0098b4ec:
    uStack_10 = *(undefined8 *)(param_5 + (ulong)uVar1 * 8);
    uStack_8 = *(undefined8 *)(lVar3 + 0x40);
    *(undefined4 *)(lVar3 + 0x48) = 1;
  }
  else {
    uVar4 = param_7 - uVar1;
    if (uVar4 < 2) goto LAB_0098b4ec;
    uStack_10 = *(undefined8 *)(param_5 + (ulong)uVar1 * 8);
    uVar4 = 2;
    uStack_8 = *(undefined8 *)(param_5 + (ulong)(uVar1 + 1) * 8);
  }
  lift_icall((void *)(lVar3 + 0x18), param_1,param_2,*param_3,&uStack_10);
  iVar2 = *(int *)(lVar3 + 0x48);
  *param_6 = *param_6 + uVar4;
  *(uint *)(lVar3 + 0x50) = *(int *)(lVar3 + 0x50) - uVar4;
  if (iVar2 != 0) {
    return;
  }
LAB_0098b580:
  *param_3 = *param_3 + 1;
  return;
}


static lift_fn_register lift_reg_FUN_0098b4a8(0x88b4a8UL, (void *)static_cast<void (*)(long, undefined8, int *, undefined8, long, uint *, int)>(&FUN_0098b4a8));
