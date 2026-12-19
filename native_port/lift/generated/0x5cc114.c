#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cc114

/* Staff_StfScr_initvars_init() */

extern "C" void Staff_StfScr_initvars_init(void)

{
  DAT_00d51e28 = 0;
  DAT_00d51df4 = 0;
  DAT_00d51df8 = 0;
  DAT_00d51e2c = 0;
  DAT_00d51dfc = 0;
  DAT_00d51e00 = 0;
  DAT_00d51e08 = 0;
  DAT_00d51e04 = 0;
  DAT_00d51e10 = 0;
  DAT_00d51e18 = 0;
  DAT_00d51e20 = 0;
  DAT_00d51e24 = 0;
  return;
}


static lift_fn_register lift_reg_Staff_StfScr_initvars_init(0x4cc114UL, (void *)static_cast<void (*)()>(&Staff_StfScr_initvars_init));
