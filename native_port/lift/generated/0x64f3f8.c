#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x64f3f8

/* kyoka_initvars_init() */

extern "C" void kyoka_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_kyoka_initvars_init(0x54f3f8UL, (void *)static_cast<void (*)()>(&kyoka_initvars_init));
