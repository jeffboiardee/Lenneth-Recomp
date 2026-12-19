#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a9af4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* carcass_initvars_init() */

extern "C" void carcass_initvars_init(void)

{
  uRam0000000000d530a0 = 0;
  _DAT_00d53098 = 0;
  uRam0000000000d530b0 = 0;
  _DAT_00d530a8 = 0;
  DAT_00d530b8 = 0;
  DAT_00d530bc = 0;
  return;
}


static lift_fn_register lift_reg_carcass_initvars_init(0x5a9af4UL, (void *)static_cast<void (*)()>(&carcass_initvars_init));
