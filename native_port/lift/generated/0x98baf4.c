#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098baf4 @ 0x98baf4

void FUN_0098baf4(long param_1) LIFT_C_LABEL("FUN_0098baf4");
void FUN_0098baf4(long param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  long lVar4;
  uint uVar5;
  long in_x4;
  uint *in_x5;
  int in_w6;
  long lVar6;
  
  lVar6 = *(long *)(param_1 + 600);
  uVar5 = *(uint *)(lVar6 + 0x28);
  if (uVar5 == 0) {
    lVar4 = lift_icall((void *)(*(long *)(param_1 + 8) + 0x38), param_1,*(undefined8 *)(lVar6 + 0x10),*(undefined4 *)(lVar6 + 0x24),
                       *(undefined4 *)(lVar6 + 0x20),0);
    uVar5 = *(uint *)(lVar6 + 0x28);
    *(long *)(lVar6 + 0x18) = lVar4;
  }
  else {
    lVar4 = *(long *)(lVar6 + 0x18);
  }
  uVar1 = in_w6 - *in_x5;
  uVar2 = *(int *)(param_1 + 0x8c) - *(int *)(lVar6 + 0x24);
  uVar3 = *(int *)(lVar6 + 0x20) - uVar5;
  if (uVar2 < uVar1) {
    uVar1 = uVar2;
  }
  if (uVar3 < uVar1) {
    uVar1 = uVar3;
  }
  lift_icall((void *)(*(long *)(param_1 + 0x290) + 8), param_1,lVar4 + (ulong)uVar5 * 8,in_x4 + (ulong)*in_x5 * 8,uVar1);
  *in_x5 = *in_x5 + uVar1;
  uVar1 = uVar1 + *(int *)(lVar6 + 0x28);
  *(uint *)(lVar6 + 0x28) = uVar1;
  if (*(uint *)(lVar6 + 0x20) <= uVar1) {
    *(undefined4 *)(lVar6 + 0x28) = 0;
    *(uint *)(lVar6 + 0x24) = *(int *)(lVar6 + 0x24) + *(uint *)(lVar6 + 0x20);
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098baf4(0x88baf4UL, (void *)static_cast<void (*)(long)>(&FUN_0098baf4));
