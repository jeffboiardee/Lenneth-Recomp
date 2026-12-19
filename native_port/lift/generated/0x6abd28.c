#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6abd28

/* dark_ld_initvars_init() */

extern "C" void dark_ld_initvars_init(void)

{
  DAT_00d53160 = 0;
  DAT_00d53168 = 0;
  DAT_00d53170 = 0;
  DAT_00d53178 = 0;
  DAT_00d53180 = 0;
  DAT_00d53188 = 0;
  return;
}


static lift_fn_register lift_reg_dark_ld_initvars_init(0x5abd28UL, (void *)static_cast<void (*)()>(&dark_ld_initvars_init));
