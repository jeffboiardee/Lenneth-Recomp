#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e6924

/* wolf_initvars_init() */

extern "C" void wolf_initvars_init(void)

{
  DAT_00d53980 = 0;
  DAT_00d53988 = 0;
  DAT_00d53990 = 0;
  DAT_00d53998 = 0;
  DAT_00d539a0 = 0;
  DAT_00d539a8 = 0;
  DAT_00d539b0 = 0;
  DAT_00d539b8 = 0;
  DAT_00d539c0 = 0;
  return;
}


static lift_fn_register lift_reg_wolf_initvars_init(0x5e6924UL, (void *)static_cast<void (*)()>(&wolf_initvars_init));
