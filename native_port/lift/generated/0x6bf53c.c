#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6bf53c

/* fry2b_initvars_init() */

extern "C" void fry2b_initvars_init(void)

{
  DAT_00d534ac = 0;
  DAT_00d534b0 = 0;
  DAT_00d534b4 = 0;
  DAT_00d534b8 = 0;
  DAT_00d534bc = 0;
  DAT_00d534c0 = 0;
  DAT_00d534c4 = 0;
  DAT_00d534a4 = 0;
  DAT_00d534a8 = 0;
  return;
}


static lift_fn_register lift_reg_fry2b_initvars_init(0x5bf53cUL, (void *)static_cast<void (*)()>(&fry2b_initvars_init));
