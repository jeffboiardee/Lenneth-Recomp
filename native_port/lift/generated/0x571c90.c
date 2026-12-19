#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x571c90

/* Field_FldCamp_initvars_init() */

extern "C" void Field_FldCamp_initvars_init(void)

{
  DAT_00d49110 = 0;
  return;
}


static lift_fn_register lift_reg_Field_FldCamp_initvars_init(0x471c90UL, (void *)static_cast<void (*)()>(&Field_FldCamp_initvars_init));
