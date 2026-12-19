#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x652af0

/* ruins_initvars_init() */

extern "C" void ruins_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_ruins_initvars_init(0x552af0UL, (void *)static_cast<void (*)()>(&ruins_initvars_init));
