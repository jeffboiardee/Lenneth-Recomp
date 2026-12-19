#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetPadRepeatStatus @ 0x4ea494

/* xpLibpad_GetPadRepeatStatus(unsigned int) */

undefined4 xpLibpad_GetPadRepeatStatus(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_00c25f20, 0, 8);
  if (param_1 != 0) {
    uVar1 = 0;
  }
  return uVar1;
}


static lift_fn_register lift_reg_xpLibpad_GetPadRepeatStatus(0x3ea494UL, (void *)static_cast<undefined4 (*)(uint)>(&xpLibpad_GetPadRepeatStatus));
