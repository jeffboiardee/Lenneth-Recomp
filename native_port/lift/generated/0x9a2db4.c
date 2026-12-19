#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009a2db4 @ 0x9a2db4

void FUN_009a2db4(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_009a2db4");
void FUN_009a2db4(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  
  lVar3 = *(long *)(param_1 + 0x248);
  if (*(int *)(lVar3 + 0x60) == 0) {
    iVar2 = lift_icall((void *)(*(long *)(param_1 + 0x250) + 0x18), param_1,lVar3 + 0x10);
    if (iVar2 == 0) {
      return;
    }
    *(undefined4 *)(lVar3 + 0x60) = 1;
  }
  uVar1 = *(uint *)(param_1 + 0x1ac);
  lift_icall((void *)(*(long *)(param_1 + 600) + 8), param_1,lVar3 + 0x10,lVar3 + 100,uVar1,param_2,param_3,param_4);
  if (uVar1 <= *(uint *)(lVar3 + 100)) {
    *(undefined4 *)(lVar3 + 0x60) = 0;
    *(undefined4 *)(lVar3 + 100) = 0;
  }
  return;
}


static lift_fn_register lift_reg_FUN_009a2db4(0x8a2db4UL, (void *)static_cast<void (*)(long, undefined8, undefined8, undefined4)>(&FUN_009a2db4));
