#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e4800

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* wize_initvars_init() */

extern "C" void wize_initvars_init(void)

{
  DAT_00d538d8 = 0;
  _DAT_00d538f0 = 0;
  _DAT_00d538e8 = 0;
  _DAT_00d53900 = 0;
  _DAT_00d538f8 = 0;
  uRam0000000000d53910 = 0;
  _DAT_00d53908 = 0;
  uRam0000000000d53920 = 0;
  _DAT_00d53918 = 0;
  uRam0000000000d53930 = 0;
  _DAT_00d53928 = 0;
  uRam0000000000d53940 = 0;
  _DAT_00d53938 = 0;
  uRam0000000000d53950 = 0;
  _DAT_00d53948 = 0;
  uRam0000000000d53960 = 0;
  _DAT_00d53958 = 0;
  uRam0000000000d53970 = 0;
  _DAT_00d53968 = 0;
  return;
}


static lift_fn_register lift_reg_wize_initvars_init(0x5e4800UL, (void *)static_cast<void (*)()>(&wize_initvars_init));
