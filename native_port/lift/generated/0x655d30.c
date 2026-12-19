#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x655d30

/* deadboss_initvars_init() */

extern "C" void deadboss_initvars_init(void)

{
  *(uint32_t *)&DAT_00d528d0 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d528d4 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d528d8 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_deadboss_initvars_init(0x555d30UL, (void *)static_cast<void (*)()>(&deadboss_initvars_init));
