#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x691d7c

/* efreet_initvars_init() */

extern "C" void efreet_initvars_init(void)

{
  *(undefined4 *)lift_load(&PTR_efloop_se_00bc3740, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_efreet_initvars_init(0x591d7cUL, (void *)static_cast<void (*)()>(&efreet_initvars_init));
