#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00986d34 @ 0x986d34

void FUN_00986d34(long param_1) LIFT_C_LABEL("FUN_00986d34");
void FUN_00986d34(long param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(param_1 + 0x268);
  *(undefined8 *)(param_1 + 0x130) = 0;
  *(undefined4 *)(param_1 + 0xac) = 0;
  *(undefined4 *)(param_1 + 0x23c) = 0;
  *(undefined4 *)(lVar1 + 0x18) = 0;
  *(undefined4 *)(lVar1 + 0x1c) = 0;
  *(undefined4 *)(lVar1 + 0x24) = 0;
  *(undefined8 *)(lVar1 + 0xf8) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_00986d34(0x886d34UL, (void *)static_cast<void (*)(long)>(&FUN_00986d34));
