#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a39ec

/* banshee_initvars_init() */

extern "C" void banshee_initvars_init(void)

{
  DAT_00d53020 = 0;
  DAT_00d53028 = 0;
  return;
}


static lift_fn_register lift_reg_banshee_initvars_init(0x5a39ecUL, (void *)static_cast<void (*)()>(&banshee_initvars_init));
