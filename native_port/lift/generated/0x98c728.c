#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c728 @ 0x98c728

void FUN_0098c728(long *param_1) LIFT_C_LABEL("FUN_0098c728");
void FUN_0098c728(long *param_1)

{
  long lVar1;
  
  lVar1 = *param_1;
  *(undefined8 *)(lVar1 + 0x80) = 0;
  *(undefined4 *)(lVar1 + 0x28) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0098c728(0x88c728UL, (void *)static_cast<void (*)(long *)>(&FUN_0098c728));
