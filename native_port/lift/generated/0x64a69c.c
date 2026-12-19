#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x64a69c

/* bm_numa_initvars_init() */

extern "C" void bm_numa_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_bm_numa_initvars_init(0x54a69cUL, (void *)static_cast<void (*)()>(&bm_numa_initvars_init));
