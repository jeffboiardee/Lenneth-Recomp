#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6cd7ac

/* lvy_initvars_init() */

extern "C" void lvy_initvars_init(void)

{
  *(uint32_t *)&DAT_00d53678 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_lvy_initvars_init(0x5cd7acUL, (void *)static_cast<void (*)()>(&lvy_initvars_init));
