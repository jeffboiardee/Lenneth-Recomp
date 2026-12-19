#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a39ec

/* banshee_initvars_init() */

extern "C" void banshee_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53020 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53028 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_banshee_initvars_init(0x5a39ecUL, (void *)static_cast<void (*)()>(&banshee_initvars_init));
