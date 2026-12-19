#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6b7ed8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* eye_initvars_init() */

extern "C" void eye_initvars_init(void)

{
  DAT_00d533bc = 0;
  _DAT_00d533d0 = 0;
  _DAT_00d533c8 = 0;
  _DAT_00d533e0 = 0;
  _DAT_00d533d8 = 0;
  uRam0000000000d533f0 = 0;
  _DAT_00d533e8 = 0;
  uRam0000000000d53400 = 0;
  _DAT_00d533f8 = 0;
  uRam0000000000d53410 = 0;
  _DAT_00d53408 = 0;
  uRam0000000000d53420 = 0;
  _DAT_00d53418 = 0;
  uRam0000000000d53430 = 0;
  _DAT_00d53428 = 0;
  uRam0000000000d53440 = 0;
  _DAT_00d53438 = 0;
  uRam0000000000d53450 = 0;
  _DAT_00d53448 = 0;
  return;
}


static lift_fn_register lift_reg_eye_initvars_init(0x5b7ed8UL, (void *)static_cast<void (*)()>(&eye_initvars_init));
