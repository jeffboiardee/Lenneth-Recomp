#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099cb18 @ 0x99cb18

void FUN_0099cb18(long param_1) LIFT_C_LABEL("FUN_0099cb18");
void FUN_0099cb18(long param_1)

{
  long lVar1;
  
  *(undefined4 *)(param_1 + 0xb0) = 0;
  lVar1 = *(long *)(param_1 + 0x250);
  if (1 < *(int *)(param_1 + 0x1c0)) {
    *(undefined4 *)(lVar1 + 0x28) = 0;
    *(undefined4 *)(lVar1 + 0x30) = 1;
    *(undefined4 *)(lVar1 + 0x2c) = 0;
    return;
  }
  if (*(int *)(param_1 + 0x1b0) == 1) {
    *(undefined4 *)(lVar1 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0x4c);
    *(undefined4 *)(lVar1 + 0x28) = 0;
    *(undefined4 *)(lVar1 + 0x2c) = 0;
    return;
  }
  *(undefined4 *)(lVar1 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0xc);
  *(undefined4 *)(lVar1 + 0x28) = 0;
  *(undefined4 *)(lVar1 + 0x2c) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0099cb18(0x89cb18UL, (void *)static_cast<void (*)(long)>(&FUN_0099cb18));
