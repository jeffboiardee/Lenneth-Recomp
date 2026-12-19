#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ExplanationBoxOutSmartPhone @ 0x44c824

/* ExplanationBoxOutSmartPhone(int, int, int, int) */

void ExplanationBoxOutSmartPhone(int param_1,int param_2,int param_3,int param_4)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))lift_load(&DAT_00c24000, 0, 8);
  *(undefined1 *)(lift_load(&DAT_00c24000, 0, 8) + 0x28) = 1;
  *(int *)(lVar1 + 0x2c) = param_1;
  *(int *)(lVar1 + 0x30) = param_2;
  *(int *)(lVar1 + 0x34) = param_3;
  *(int *)(lVar1 + 0x38) = param_4;
  return;
}


static lift_fn_register lift_reg_ExplanationBoxOutSmartPhone(0x34c824UL, (void *)static_cast<void (*)(int, int, int, int)>(&ExplanationBoxOutSmartPhone));
