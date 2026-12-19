#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b9f0 @ 0x98b9f0

void FUN_0098b9f0(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                 undefined8 param_5,int *param_6) LIFT_C_LABEL("FUN_0098b9f0");
void FUN_0098b9f0(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                 undefined8 param_5,int *param_6)

{
  uint uVar1;
  undefined8 uVar2;
  long lVar3;
  uint uVar4;
  
  lVar3 = *(long *)(param_1 + 600);
  uVar4 = *(uint *)(lVar3 + 0x28);
  if (uVar4 == 0) {
    uVar2 = lift_icall((void *)(*(long *)(param_1 + 8) + 0x38), param_1,*(undefined8 *)(lVar3 + 0x10),*(undefined4 *)(lVar3 + 0x24),
                       *(undefined4 *)(lVar3 + 0x20),1);
    uVar4 = *(uint *)(lVar3 + 0x28);
    *(undefined8 *)(lVar3 + 0x18) = uVar2;
  }
  else {
    uVar2 = *(undefined8 *)(lVar3 + 0x18);
  }
  lift_icall((void *)(*(long *)(param_1 + 0x280) + 8), param_1,param_2,param_3,param_4,uVar2,lVar3 + 0x28,*(undefined4 *)(lVar3 + 0x20));
  uVar1 = *(uint *)(lVar3 + 0x28);
  if (uVar4 < uVar1) {
    lift_icall((void *)(*(long *)(param_1 + 0x290) + 8), param_1,*(long *)(lVar3 + 0x18) + (ulong)uVar4 * 8,0,uVar1 - uVar4);
    *param_6 = *param_6 + (uVar1 - uVar4);
    uVar1 = *(uint *)(lVar3 + 0x28);
  }
  if (*(uint *)(lVar3 + 0x20) <= uVar1) {
    *(undefined4 *)(lVar3 + 0x28) = 0;
    *(uint *)(lVar3 + 0x24) = *(int *)(lVar3 + 0x24) + *(uint *)(lVar3 + 0x20);
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098b9f0(0x88b9f0UL, (void *)static_cast<void (*)(long, undefined8, undefined8, undefined4, undefined8, int *)>(&FUN_0098b9f0));
