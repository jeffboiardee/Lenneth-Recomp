#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099dfa4 @ 0x99dfa4

void FUN_0099dfa4(long param_1,undefined8 *param_2,undefined4 param_3,undefined8 param_4,
                 undefined8 param_5) LIFT_C_LABEL("FUN_0099dfa4");
void FUN_0099dfa4(long param_1,undefined8 *param_2,undefined4 param_3,undefined8 param_4,
                 undefined8 param_5)

{
  jcopy_sample_rows((long)(*param_2),param_3,(long)(param_4),0,param_5,*(undefined4 *)(param_1 + 0x88));
  return;
}


static lift_fn_register lift_reg_FUN_0099dfa4(0x89dfa4UL, (void *)static_cast<void (*)(long, undefined8 *, undefined4, undefined8, undefined8)>(&FUN_0099dfa4));
