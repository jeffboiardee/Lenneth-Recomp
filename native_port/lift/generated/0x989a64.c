#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00989a64 @ 0x989a64

void FUN_00989a64(long *param_1) LIFT_C_LABEL("FUN_00989a64");
void FUN_00989a64(long *param_1)

{
  long lVar1;
  undefined4 uVar2;
  long lVar3;
  undefined8 *puVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  
  lVar7 = param_1[0x48];
  if (*(int *)(lVar7 + 0x10) == 0) {
    if ((*(int *)((long)param_1 + 0x6c) != 0) && (param_1[0x14] == 0)) {
      if ((*(int *)((long)param_1 + 0x74) == 0) || (*(int *)((long)param_1 + 0x84) == 0)) {
        if (*(int *)((long)param_1 + 0x7c) == 0) {
          puVar4 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar4 + 5) = 0x2f;
          lift_fcall((unsigned long)(*puVar4), param_1);
        }
        else {
          param_1[0x52] = *(long *)(lVar7 + 0x20);
        }
      }
      else {
        param_1[0x52] = *(long *)(lVar7 + 0x28);
        *(undefined4 *)(lVar7 + 0x10) = 1;
      }
    }
    lift_icall((void *)(param_1[0x4f]), param_1);
    lift_icall((void *)(param_1[0x4a] + 0x10), param_1);
    if (*(int *)((long)param_1 + 0x5c) == 0) {
      if (*(int *)(lVar7 + 0x1c) == 0) {
        lift_icall((void *)(param_1[0x51]), param_1);
      }
      lift_icall((void *)(param_1[0x50]), param_1);
      if (*(int *)((long)param_1 + 0x6c) != 0) {
        lift_icall((void *)(param_1[0x52]), param_1,*(undefined4 *)(lVar7 + 0x10));
      }
      uVar2 = 3;
      if (*(int *)(lVar7 + 0x10) == 0) {
        uVar2 = 0;
      }
      lift_icall((void *)(param_1[0x4b]), param_1,uVar2);
      lift_icall((void *)(param_1[0x49]), param_1,0);
    }
  }
  else {
    puVar4 = (undefined8 *)param_1[0x52];
    *(undefined4 *)(lVar7 + 0x10) = 0;
    lift_fcall((unsigned long)(*puVar4), param_1,0);
    lift_icall((void *)(param_1[0x4b]), param_1,2);
    lift_icall((void *)(param_1[0x49]), param_1,2);
  }
  lVar3 = param_1[2];
  if (lVar3 != 0) {
    iVar6 = *(int *)(lVar7 + 0x18);
    lVar1 = param_1[0xb];
    iVar5 = 2;
    if (*(int *)(lVar7 + 0x10) == 0) {
      iVar5 = 1;
    }
    *(int *)(lVar3 + 0x18) = iVar6;
    iVar5 = iVar5 + iVar6;
    *(int *)(lVar3 + 0x1c) = iVar5;
    if (((int)lVar1 != 0) && (*(int *)(param_1[0x4c] + 0x24) == 0)) {
      iVar6 = 2;
      if (*(int *)((long)param_1 + 0x84) == 0) {
        iVar6 = 1;
      }
      *(int *)(lVar3 + 0x1c) = iVar6 + iVar5;
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_00989a64(0x889a64UL, (void *)static_cast<void (*)(long *)>(&FUN_00989a64));
