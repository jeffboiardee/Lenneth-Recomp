#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetPadRepeatTime @ 0x4ea438

/* xpLibpad_SetPadRepeatTime(unsigned char) */

void xpLibpad_SetPadRepeatTime(uchar param_1)

{
  DAT_00bf6030 = (uint)param_1;
  if (param_1 < 5) {
    DAT_00bf6030 = 4;
  }
  return;
}


static lift_fn_register lift_reg_xpLibpad_SetPadRepeatTime(0x3ea438UL, (void *)static_cast<void (*)(uchar)>(&xpLibpad_SetPadRepeatTime));
