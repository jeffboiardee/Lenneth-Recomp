#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6dbc94

/* sea_fish_initvars_init() */

extern "C" void sea_fish_initvars_init(void)

{
  DAT_00d537d0 = 0;
  DAT_00d537d8 = 0;
  DAT_00d537e0 = 0;
  DAT_00d537e8 = 0;
  return;
}


static lift_fn_register lift_reg_sea_fish_initvars_init(0x5dbc94UL, (void *)static_cast<void (*)()>(&sea_fish_initvars_init));
