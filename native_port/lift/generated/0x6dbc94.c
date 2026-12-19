#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6dbc94

/* sea_fish_initvars_init() */

extern "C" void sea_fish_initvars_init(void)

{
  *(uint64_t *)&DAT_00d537d0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d537d8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d537e0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d537e8 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_sea_fish_initvars_init(0x5dbc94UL, (void *)static_cast<void (*)()>(&sea_fish_initvars_init));
