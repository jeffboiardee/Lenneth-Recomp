#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6aacbc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* crab_initvars_init() */

extern "C" void crab_initvars_init(void)

{
  uRam0000000000d53130 = 0;
  _DAT_00d53128 = 0;
  uRam0000000000d53140 = 0;
  _DAT_00d53138 = 0;
  uRam0000000000d53110 = 0;
  _DAT_00d53108 = 0;
  uRam0000000000d53120 = 0;
  _DAT_00d53118 = 0;
  uRam0000000000d530f0 = 0;
  _DAT_00d530e8 = 0;
  uRam0000000000d53100 = 0;
  _DAT_00d530f8 = 0;
  uRam0000000000d530d0 = 0;
  _DAT_00d530c8 = 0;
  uRam0000000000d530e0 = 0;
  _DAT_00d530d8 = 0;
  DAT_00d53148 = 0;
  DAT_00d53150 = 0;
  return;
}


static lift_fn_register lift_reg_crab_initvars_init(0x5aacbcUL, (void *)static_cast<void (*)()>(&crab_initvars_init));
