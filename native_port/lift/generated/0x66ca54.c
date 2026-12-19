#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x66ca54

/* jail_initvars_init() */

extern "C" void jail_initvars_init(void)

{
  DAT_00d52ae8 = 0;
  DAT_00d52aec = 0;
  return;
}


static lift_fn_register lift_reg_jail_initvars_init(0x56ca54UL, (void *)static_cast<void (*)()>(&jail_initvars_init));
