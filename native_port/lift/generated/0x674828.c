#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x674828

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* lawfa_initvars_init() */

extern "C" void lawfa_initvars_init(void)

{
  DAT_00d52b78 = 0;
  DAT_00d52b7c = 0;
  DAT_00d52b80 = 0;
  DAT_00d52b84 = 0;
  DAT_00d52b88 = 0;
  DAT_00d52b8c = 0;
  DAT_00d52b90 = 0;
  DAT_00d52b94 = 0;
  _DAT_00d52b98 = 0;
  DAT_00d52ba0 = 0;
  _DAT_00d52ba4 = 0;
  DAT_00d52bac = 0;
  _DAT_00d52bb0 = 0;
  DAT_00d52bb8 = 0;
  DAT_00d52bbc = 0;
  DAT_00d52bc0 = 0;
  DAT_00d52bc4 = 0;
  return;
}


static lift_fn_register lift_reg_lawfa_initvars_init(0x574828UL, (void *)static_cast<void (*)()>(&lawfa_initvars_init));
