#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x531d7c

/* Field_FldInit_initvars_init() */

extern "C" void Field_FldInit_initvars_init(void)

{
  *(uint32_t *)&DAT_00d48d48 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldInit_initvars_init(0x431d7cUL, (void *)static_cast<void (*)()>(&Field_FldInit_initvars_init));
