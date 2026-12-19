#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a1f3c

/* b_bane_initvars_init() */

extern "C" void b_bane_initvars_init(void)

{
  DAT_00d53008 = 0;
  DAT_00d53010 = 0;
  return;
}


static lift_fn_register lift_reg_b_bane_initvars_init(0x5a1f3cUL, (void *)static_cast<void (*)()>(&b_bane_initvars_init));
