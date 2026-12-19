#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098be40 @ 0x98be40

void FUN_0098be40(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 *param_4) LIFT_C_LABEL("FUN_0098be40");
void FUN_0098be40(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 *param_4)

{
  *param_4 = param_3;
  return;
}


static lift_fn_register lift_reg_FUN_0098be40(0x88be40UL, (void *)static_cast<void (*)(undefined8, undefined8, undefined8, undefined8 *)>(&FUN_0098be40));
