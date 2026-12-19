#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6b5974

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* early1_initvars_init() */

extern "C" void early1_initvars_init(void)

{
  DAT_00d53278 = 0;
  DAT_00d5327c = 0;
  DAT_00d53280 = 0;
  _DAT_00d53284 = 0;
  _DAT_00d5328c = 0;
  DAT_00d53294 = 0;
  _DAT_00d53298 = 0;
  _DAT_00d532a0 = 0;
  DAT_00d532a8 = 0;
  _DAT_00d532ac = 0;
  _DAT_00d532b4 = 0;
  DAT_00d532bc = 0;
  DAT_00d532c0 = 0;
  DAT_00d532c4 = 0;
  DAT_00d532d0 = 0;
  DAT_00d532c8 = 0;
  uRam0000000000d532e0 = 0;
  _DAT_00d532d8 = 0;
  uRam0000000000d532f0 = 0;
  DAT_00d532e8 = 0;
  uRam0000000000d53300 = 0;
  _DAT_00d532f8 = 0;
  uRam0000000000d53310 = 0;
  DAT_00d53308 = 0;
  uRam0000000000d53320 = 0;
  _DAT_00d53318 = 0;
  uRam0000000000d53330 = 0;
  DAT_00d53328 = 0;
  uRam0000000000d53340 = 0;
  _DAT_00d53338 = 0;
  uRam0000000000d53350 = 0;
  DAT_00d53348 = 0;
  uRam0000000000d53360 = 0;
  _DAT_00d53358 = 0;
  DAT_00d53370 = 0;
  DAT_00d53368 = 0;
  uRam0000000000d53380 = 0;
  _DAT_00d53378 = 0;
  DAT_00d53388 = 0;
  return;
}


static lift_fn_register lift_reg_early1_initvars_init(0x5b5974UL, (void *)static_cast<void (*)()>(&early1_initvars_init));
