#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b0f0 @ 0x98b0f0

void FUN_0098b0f0(long param_1) LIFT_C_LABEL("FUN_0098b0f0");
void FUN_0098b0f0(long param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(param_1 + 0x280);
  *(undefined4 *)(lVar1 + 0x50) = *(undefined4 *)(param_1 + 0x8c);
  *(undefined4 *)(lVar1 + 0x48) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0098b0f0(0x88b0f0UL, (void *)static_cast<void (*)(long)>(&FUN_0098b0f0));
