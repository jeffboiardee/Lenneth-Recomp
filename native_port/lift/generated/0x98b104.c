#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b104 @ 0x98b104

void FUN_0098b104(long param_1,undefined8 param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6) LIFT_C_LABEL("FUN_0098b104");
void FUN_0098b104(long param_1,undefined8 param_2,int *param_3,undefined8 param_4,long param_5,
                 uint *param_6)

{
  lift_icall((void *)(*(long *)(param_1 + 0x280) + 0x18), param_1,param_2,*param_3,param_5 + (ulong)*param_6 * 8);
  *param_6 = *param_6 + 1;
  *param_3 = *param_3 + 1;
  return;
}


static lift_fn_register lift_reg_FUN_0098b104(0x88b104UL, (void *)static_cast<void (*)(long, undefined8, int *, undefined8, long, uint *)>(&FUN_0098b104));
