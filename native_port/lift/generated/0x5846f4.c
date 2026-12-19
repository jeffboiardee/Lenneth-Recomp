#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5846f4

/* Field_FldTrea_initvars_init() */

extern "C" void Field_FldTrea_initvars_init(void)

{
  *(uint32_t *)&DAT_00d491c0 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldTrea_initvars_init(0x4846f4UL, (void *)static_cast<void (*)()>(&Field_FldTrea_initvars_init));
