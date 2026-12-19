#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6b3ad0

/* early2_initvars_init() */

extern "C" void early2_initvars_init(void)

{
  DAT_00d531f0 = 0;
  DAT_00d531f8 = 0;
  DAT_00d53200 = 0;
  DAT_00d53208 = 0;
  DAT_00d53210 = 0;
  DAT_00d53218 = 0;
  DAT_00d53220 = 0;
  DAT_00d53228 = 0;
  DAT_00d53230 = 0;
  DAT_00d53238 = 0;
  DAT_00d5323c = 0;
  return;
}


static lift_fn_register lift_reg_early2_initvars_init(0x5b3ad0UL, (void *)static_cast<void (*)()>(&early2_initvars_init));
