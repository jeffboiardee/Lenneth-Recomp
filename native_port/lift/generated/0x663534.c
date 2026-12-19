#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x663534

/* fray2_initvars_init() */

extern "C" void fray2_initvars_init(void)

{
  *(uint32_t *)&DAT_00c0ffa8 = (uint32_t)(0x80);
  DAT_00d52a18 = 0;
  DAT_00d52a1c = 0;
  DAT_00d52a20 = 0;
  DAT_00d52a24 = 0;
  DAT_00d52a28 = 0;
  return;
}


static lift_fn_register lift_reg_fray2_initvars_init(0x563534UL, (void *)static_cast<void (*)()>(&fray2_initvars_init));
