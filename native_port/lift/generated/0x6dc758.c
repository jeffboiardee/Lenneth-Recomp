#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6dc758

/* spect_initvars_init() */

extern "C" void spect_initvars_init(void)

{
  DAT_00d537f8 = 0;
  DAT_00d53800 = 0;
  DAT_00d53808 = 0;
  DAT_00d53810 = 0;
  return;
}


static lift_fn_register lift_reg_spect_initvars_init(0x5dc758UL, (void *)static_cast<void (*)()>(&spect_initvars_init));
