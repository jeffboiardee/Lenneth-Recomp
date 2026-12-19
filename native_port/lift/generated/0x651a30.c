#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x651a30

/* pyramid_initvars_init() */

extern "C" void pyramid_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_pyramid_initvars_init(0x551a30UL, (void *)static_cast<void (*)()>(&pyramid_initvars_init));
