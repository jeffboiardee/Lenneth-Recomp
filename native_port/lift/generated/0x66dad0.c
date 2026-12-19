#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x66dad0

/* jeike_initvars_init() */

extern "C" void jeike_initvars_init(void)

{
  DAT_00d52af8 = 0;
  DAT_00d52b08 = 0;
  return;
}


static lift_fn_register lift_reg_jeike_initvars_init(0x56dad0UL, (void *)static_cast<void (*)()>(&jeike_initvars_init));
