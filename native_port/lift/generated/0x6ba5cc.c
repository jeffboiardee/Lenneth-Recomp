#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ba5cc

/* fry2_2_initvars_init() */

extern "C" void fry2_2_initvars_init(void)

{
  *(uint32_t *)&DAT_00c11564 = (uint32_t)(0x80);
  DAT_00d53460 = 0;
  DAT_00d53464 = 0;
  DAT_00d53468 = 0;
  DAT_00d5346c = 0;
  DAT_00d53470 = 0;
  return;
}


static lift_fn_register lift_reg_fry2_2_initvars_init(0x5ba5ccUL, (void *)static_cast<void (*)()>(&fry2_2_initvars_init));
