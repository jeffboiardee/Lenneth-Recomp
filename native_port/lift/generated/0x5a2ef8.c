#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5a2ef8

/* Field_FldPause_initvars_init() */

extern "C" void Field_FldPause_initvars_init(void)

{
  free(lift_load_arg(&DAT_00d4e650));
  *(uint64_t *)&DAT_00d4e650 = (uint64_t)((void *)0x0);
  DAT_00d4e658 = 0;
  *(uint16_t *)&DAT_00d4e65c = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldPause_initvars_init(0x4a2ef8UL, (void *)static_cast<void (*)()>(&Field_FldPause_initvars_init));
