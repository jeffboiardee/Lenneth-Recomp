#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5489b0

/* Field_FldVal_initvars_init() */

extern "C" void Field_FldVal_initvars_init(void)

{
  *(uint32_t *)&DAT_00d48f00 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldVal_initvars_init(0x4489b0UL, (void *)static_cast<void (*)()>(&Field_FldVal_initvars_init));
