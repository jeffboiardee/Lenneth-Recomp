#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetReadPad @ 0x4ea4a8

/* xpLibpad_SetReadPad(unsigned int) */

uint xpLibpad_SetReadPad(uint param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_xpLibpad_SetReadPad(0x3ea4a8UL, (void *)static_cast<uint (*)(uint)>(&xpLibpad_SetReadPad));
