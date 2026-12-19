#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspSasSetDefParam @ 0x5c9a6c

void pspSasSetDefParam(undefined8 *param_1,undefined8 param_2,undefined4 param_3)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_00a10d60, 0, 8);
  param_1[2] = (undefined8)(param_2);
  *(undefined4 *)(param_1 + 3) = param_3;
  *(undefined4 *)((long)param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 1) = 1;
  *param_1 = (undefined8)(uVar1);
  param_1[4] = (undefined8)(0);
  return;
}


static lift_fn_register lift_reg_pspSasSetDefParam(0x4c9a6cUL, (void *)static_cast<void (*)(undefined8 *, undefined8, undefined4)>(&pspSasSetDefParam));
