#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098b964(long param_1) LIFT_C_LABEL("FUN_0098b964");
extern "C" void FUN_0098b9f0(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                 undefined8 param_5,int *param_6) LIFT_C_LABEL("FUN_0098b9f0");
// FUN_0098b84c @ 0x98b84c

void FUN_0098b84c(long *param_1,int param_2) LIFT_C_LABEL("FUN_0098b84c");
void FUN_0098b84c(long *param_1,int param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  long lVar3;
  
  lVar3 = param_1[0x4b];
  if (param_2 == 2) {
    if (*(long *)(lVar3 + 0x10) == 0) {
      puVar2 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar2 + 5) = 3;
      lift_fcall((unsigned long)(*puVar2));
    }
    *(undefined4 *)(lVar3 + 0x28) = 0;
    *(undefined4 *)(lVar3 + 0x24) = 0;
    *(undefined1 **)(lVar3 + 8) = lift_code_addr(LAB_0098baf4);
    return;
  }
  if (param_2 == 3) {
    if (*(long *)(lVar3 + 0x10) == 0) {
      puVar2 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar2 + 5) = 3;
      lift_fcall((unsigned long)(*puVar2));
    }
    *(undefined4 *)(lVar3 + 0x28) = 0;
    *(undefined4 *)(lVar3 + 0x24) = 0;
    *(void **)(lVar3 + 8) = lift_code_addr((const void *)FUN_0098b9f0);
    return;
  }
  if (param_2 == 0) {
    if (*(int *)((long)param_1 + 0x6c) == 0) {
      *(undefined8 *)(lVar3 + 8) = *(undefined8 *)(param_1[0x50] + 8);
    }
    else {
      *(void **)(lVar3 + 8) = lift_code_addr((const void *)FUN_0098b964);
      if (*(long *)(lVar3 + 0x18) == 0) {
        uVar1 = lift_icall((void *)(param_1[1] + 0x38), param_1,*(undefined8 *)(lVar3 + 0x10),0,*(undefined4 *)(lVar3 + 0x20),1);
        *(undefined8 *)(lVar3 + 0x18) = uVar1;
      }
    }
  }
  else {
    puVar2 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar2 + 5) = 3;
    lift_fcall((unsigned long)(*puVar2));
  }
  *(undefined4 *)(lVar3 + 0x28) = 0;
  *(undefined4 *)(lVar3 + 0x24) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0098b84c(0x88b84cUL, (void *)static_cast<void (*)(long *, int)>(&FUN_0098b84c));
