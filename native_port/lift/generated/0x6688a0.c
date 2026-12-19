#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6688a0

/* gano_initvars_init() */

extern "C" void gano_initvars_init(void)

{
  DAT_00d52a80 = 0;
  *(uint64_t *)&DAT_00d52a88 = (uint64_t)(0);
  DAT_00d52a90 = 0;
  DAT_00d52a94 = 0;
  return;
}


static lift_fn_register lift_reg_gano_initvars_init(0x5688a0UL, (void *)static_cast<void (*)()>(&gano_initvars_init));
