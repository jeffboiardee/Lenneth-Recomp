#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009a3224 @ 0x9a3224

void FUN_009a3224(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_009a3224");
void FUN_009a3224(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4)

{
  lift_icall((void *)(*(long *)(param_1 + 600) + 8), param_1,0,0,0,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_FUN_009a3224(0x8a3224UL, (void *)static_cast<void (*)(long, undefined8, undefined8, undefined4)>(&FUN_009a3224));
