#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x650920

/* grave_initvars_init() */

extern "C" void grave_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_grave_initvars_init(0x550920UL, (void *)static_cast<void (*)()>(&grave_initvars_init));
