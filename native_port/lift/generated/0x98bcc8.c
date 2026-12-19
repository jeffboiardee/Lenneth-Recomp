#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098bcc8 @ 0x98bcc8

void FUN_0098bcc8(long param_1) LIFT_C_LABEL("FUN_0098bcc8");
void FUN_0098bcc8(long param_1)

{
  undefined4 uVar1;
  long lVar2;
  
  lVar2 = *(long *)(param_1 + 0x280);
  uVar1 = *(undefined4 *)(param_1 + 0x1a4);
  *(undefined4 *)(lVar2 + 0xbc) = *(undefined4 *)(param_1 + 0x8c);
  *(undefined4 *)(lVar2 + 0xb8) = uVar1;
  return;
}


static lift_fn_register lift_reg_FUN_0098bcc8(0x88bcc8UL, (void *)static_cast<void (*)(long)>(&FUN_0098bcc8));
