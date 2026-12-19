#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x506be8

/* Camp_CmpGod_initvars_init() */

extern "C" void Camp_CmpGod_initvars_init(void)

{
  *(uint32_t *)&DAT_00d47d28 = (uint32_t)(0);
  DAT_00d47d2c = 0;
  return;
}


static lift_fn_register lift_reg_Camp_CmpGod_initvars_init(0x406be8UL, (void *)static_cast<void (*)()>(&Camp_CmpGod_initvars_init));
