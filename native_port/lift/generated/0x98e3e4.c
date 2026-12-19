#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098e3e4 @ 0x98e3e4

void FUN_0098e3e4(long param_1) LIFT_C_LABEL("FUN_0098e3e4");
void FUN_0098e3e4(long param_1)

{
  *(undefined4 *)(*(long *)(param_1 + 0x290) + 0x38) = 1;
  return;
}


static lift_fn_register lift_reg_FUN_0098e3e4(0x88e3e4UL, (void *)static_cast<void (*)(long)>(&FUN_0098e3e4));
