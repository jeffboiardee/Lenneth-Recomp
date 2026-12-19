#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5630bc

/* Field_FldEct_initvars_init() */

extern "C" void Field_FldEct_initvars_init(void)

{
  DAT_00d49091 = 0;
  *(uint32_t *)&DAT_00d490a0 = (uint32_t)(0);
  DAT_00d490a4 = 0;
  *(uint32_t *)&DAT_00d490a8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d490ac = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldEct_initvars_init(0x4630bcUL, (void *)static_cast<void (*)()>(&Field_FldEct_initvars_init));
