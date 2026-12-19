#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e6924

/* wolf_initvars_init() */

extern "C" void wolf_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53980 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53988 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53990 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53998 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d539a0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d539a8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d539b0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d539b8 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d539c0 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_wolf_initvars_init(0x5e6924UL, (void *)static_cast<void (*)()>(&wolf_initvars_init));
