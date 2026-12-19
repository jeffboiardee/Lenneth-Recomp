#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099aa9c @ 0x99aa9c

void FUN_0099aa9c(long *param_1) LIFT_C_LABEL("FUN_0099aa9c");
void FUN_0099aa9c(long *param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 *puVar3;
  long lVar4;
  int iVar5;
  long *plVar6;
  undefined4 *puVar7;
  long lVar8;
  
  lVar8 = param_1[0x4e];
  iVar2 = lift_icall((void *)(param_1[0x4d] + 0x10));
  if (iVar2 == 0) {
    puVar3 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar3 + 5) = 0x19;
    lift_fcall((unsigned long)(*puVar3), param_1);
  }
  iVar2 = (int)param_1[0x38];
  if (0 < iVar2) {
    plVar6 = (long *)(param_1 + 0x39);
    puVar7 = (undefined4 *)(lVar8 + 0x2c);
    iVar5 = 0;
    do {
      lVar4 = *plVar6;
      if (*(int *)((long)param_1 + 0x13c) == 0) {
LAB_0099ab04:
        puVar3 = (undefined8 *)(*(undefined8 **)(lVar8 + ((long)*(int *)(lVar4 + 0x14) + 10) * 8));
        *puVar3 = (undefined8)(0);
        puVar3[1] = (undefined8)(0);
        puVar3[2] = (undefined8)(0);
        puVar3[3] = (undefined8)(0);
        puVar3[4] = (undefined8)(0);
        puVar3[5] = (undefined8)(0);
        puVar3[6] = (undefined8)(0);
        puVar3[7] = (undefined8)(0);
        *puVar7 = 0;
        iVar2 = *(int *)((long)param_1 + 0x13c);
        puVar7[4] = 0;
        if (iVar2 == 0) {
          iVar2 = (int)param_1[0x47];
        }
        else {
          iVar2 = *(int *)((long)param_1 + 0x21c);
        }
        if (iVar2 != 0) {
LAB_0099ab38:
          memset(*(void **)(lVar8 + ((long)*(int *)(lVar4 + 0x18) + 0x1a) * 8),0,0x100);
        }
        iVar2 = (int)param_1[0x38];
      }
      else {
        if (*(int *)((long)param_1 + 0x21c) != 0) goto LAB_0099ab38;
        if (*(int *)((long)param_1 + 0x224) == 0) goto LAB_0099ab04;
      }
      iVar5 = iVar5 + 1;
      plVar6 = (long *)(plVar6 + 1);
      puVar7 = (undefined4 *)(puVar7 + 1);
    } while (iVar5 < iVar2);
  }
  uVar1 = *(undefined4 *)((long)param_1 + 0x174);
  *(undefined8 *)(lVar8 + 0x18) = 0;
  *(undefined8 *)(lVar8 + 0x20) = 0;
  *(undefined4 *)(lVar8 + 0x28) = 0xfffffff0;
  *(undefined4 *)(lVar8 + 0x4c) = uVar1;
  return;
}


static lift_fn_register lift_reg_FUN_0099aa9c(0x89aa9cUL, (void *)static_cast<void (*)(long *)>(&FUN_0099aa9c));
