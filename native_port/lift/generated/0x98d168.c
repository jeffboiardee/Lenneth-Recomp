#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098d168 @ 0x98d168

void FUN_0098d168(long *param_1) LIFT_C_LABEL("FUN_0098d168");
void FUN_0098d168(long *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  *(undefined4 *)(puVar1 + 5) = 0x2f;
  lift_fcall((unsigned long)(*puVar1));
  return;
}


static lift_fn_register lift_reg_FUN_0098d168(0x88d168UL, (void *)static_cast<void (*)(long *)>(&FUN_0098d168));
