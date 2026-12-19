#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098bce0 @ 0x98bce0

void FUN_0098bce0(long param_1,long *param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6,int param_7) LIFT_C_LABEL("FUN_0098bce0");
void FUN_0098bce0(long param_1,long *param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6,int param_7)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  int *piVar6;
  long lVar7;
  
  lVar7 = *(long *)(param_1 + 0x280);
  iVar2 = *(int *)(param_1 + 0x1a4);
  iVar3 = *(int *)(lVar7 + 0xb8);
  if (iVar2 <= iVar3) {
    if (0 < *(int *)(param_1 + 0x38)) {
      iVar2 = 0;
      lVar4 = lVar7 + 0x18;
      lVar5 = *(long *)(param_1 + 0x130);
      piVar6 = (int *)(lVar7 + 0xc0);
      do {
        iVar2 = iVar2 + 1;
        lift_icall((void *)(lVar4 + 0x50), param_1,lVar5,*param_2 + (ulong)(uint)(*piVar6 * *param_3) * 8,lVar4);
        lVar4 = lVar4 + 8;
        lVar5 = lVar5 + 0x60;
        piVar6 = (int *)(piVar6 + 1);
        param_2 = param_2 + 1;
      } while (iVar2 < *(int *)(param_1 + 0x38));
      iVar2 = *(int *)(param_1 + 0x1a4);
    }
    *(undefined4 *)(lVar7 + 0xb8) = 0;
    iVar3 = 0;
  }
  uVar1 = param_7 - *param_6;
  if (*(uint *)(lVar7 + 0xbc) < uVar1) {
    uVar1 = *(uint *)(lVar7 + 0xbc);
  }
  if ((uint)(iVar2 - iVar3) < uVar1) {
    uVar1 = iVar2 - iVar3;
  }
  lift_icall((void *)(*(long *)(param_1 + 0x288) + 8), param_1,lVar7 + 0x18,iVar3,param_5 + (ulong)*param_6 * 8,uVar1);
  *param_6 = *param_6 + uVar1;
  iVar3 = *(int *)(param_1 + 0x1a4);
  iVar2 = uVar1 + *(int *)(lVar7 + 0xb8);
  *(int *)(lVar7 + 0xb8) = iVar2;
  *(uint *)(lVar7 + 0xbc) = *(int *)(lVar7 + 0xbc) - uVar1;
  if (iVar3 <= iVar2) {
    *param_3 = *param_3 + 1;
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098bce0(0x88bce0UL, (void *)static_cast<void (*)(long, long *, int *, undefined8, long, uint *, int)>(&FUN_0098bce0));
