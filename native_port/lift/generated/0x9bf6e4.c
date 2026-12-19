#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009bf6e4 @ 0x9bf6e4

void FUN_009bf6e4(undefined8 param_1,int param_2,int param_3) LIFT_C_LABEL("FUN_009bf6e4");
void FUN_009bf6e4(undefined8 param_1,int param_2,int param_3)

{
  malloc((ulong)(uint)(param_2 * param_3));
  return;
}


static lift_fn_register lift_reg_FUN_009bf6e4(0x8bf6e4UL, (void *)static_cast<void (*)(undefined8, int, int)>(&FUN_009bf6e4));
