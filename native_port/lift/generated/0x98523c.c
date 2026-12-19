#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_00985774(long *param_1) LIFT_C_LABEL("FUN_00985774");
// FUN_0098523c @ 0x98523c

void FUN_0098523c(long *param_1) LIFT_C_LABEL("FUN_0098523c");
void FUN_0098523c(long *param_1)

{
  undefined8 *puVar1;
  code *pcVar2;
  
  puVar1 = (undefined8 *)param_1[0x4c];
  pcVar2 = (code *)(*(void **)(*param_1 + 0x20));
  *(undefined4 *)(puVar1 + 4) = 0;
  *puVar1 = (undefined8)(lift_code_addr((const void *)FUN_00985774));
  *(undefined4 *)((long)puVar1 + 0x24) = 0;
  *(undefined4 *)(puVar1 + 5) = 1;
  lift_fcall((unsigned long)((unsigned long)pcVar2));
  lift_icall((void *)(param_1[0x4d]), param_1);
  param_1[0x18] = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0098523c(0x88523cUL, (void *)static_cast<void (*)(long *)>(&FUN_0098523c));
