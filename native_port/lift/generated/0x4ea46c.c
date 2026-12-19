#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetPadStockStatus @ 0x4ea46c

/* xpLibpad_GetPadStockStatus(unsigned int) */

undefined4 xpLibpad_GetPadStockStatus(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_00c25f14, 0, 8);
  if (param_1 != 0) {
    uVar1 = 0;
  }
  return uVar1;
}


static lift_fn_register lift_reg_xpLibpad_GetPadStockStatus(0x3ea46cUL, (void *)static_cast<undefined4 (*)(uint)>(&xpLibpad_GetPadStockStatus));
