#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x67dfc0

/* suhou_initvars_init() */

extern "C" void suhou_initvars_init(void)

{
  DAT_00d52c70 = 0;
  *(uint32_t *)&DAT_00d52c74 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_suhou_initvars_init(0x57dfc0UL, (void *)static_cast<void (*)()>(&suhou_initvars_init));
