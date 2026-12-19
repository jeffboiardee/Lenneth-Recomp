#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6c8478

/* gno2_initvars_init() */

extern "C" void gno2_initvars_init(void)

{
  DAT_00d535c8 = 0;
  DAT_00d535cc = 0;
  DAT_00d535d0 = 0;
  *(uint64_t *)&DAT_00d535d8 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_gno2_initvars_init(0x5c8478UL, (void *)static_cast<void (*)()>(&gno2_initvars_init));
