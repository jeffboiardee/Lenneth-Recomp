#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4fb540

/* cd_initvars_init() */

extern "C" void cd_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_cd_initvars_init(0x3fb540UL, (void *)static_cast<void (*)()>(&cd_initvars_init));
