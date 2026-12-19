#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00989c28 @ 0x989c28

void FUN_00989c28(long param_1) LIFT_C_LABEL("FUN_00989c28");
void FUN_00989c28(long param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(param_1 + 0x240);
  if (*(int *)(param_1 + 0x6c) != 0) {
    lift_icall((void *)(*(long *)(param_1 + 0x290) + 0x10), (param_1 + 0x290));
  }
  *(int *)(lVar1 + 0x18) = *(int *)(lVar1 + 0x18) + 1;
  return;
}


static lift_fn_register lift_reg_FUN_00989c28(0x889c28UL, (void *)static_cast<void (*)(long)>(&FUN_00989c28));
