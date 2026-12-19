#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d6978

/* mummy_initvars_init() */

extern "C" void mummy_initvars_init(void)

{
  DAT_00d53760 = 0;
  DAT_00d53768 = 0;
  DAT_00d53770 = 0;
  DAT_00d53778 = 0;
  DAT_00d53780 = 0;
  DAT_00d53788 = 0;
  return;
}


static lift_fn_register lift_reg_mummy_initvars_init(0x5d6978UL, (void *)static_cast<void (*)()>(&mummy_initvars_init));
