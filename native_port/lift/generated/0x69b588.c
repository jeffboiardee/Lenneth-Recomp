#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x69b588

/* prismmis_initvars_init() */

extern "C" void prismmis_initvars_init(void)

{
  *(uint64_t *)&DAT_00d52fd8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d52fe0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_prismmis_initvars_init(0x59b588UL, (void *)static_cast<void (*)()>(&prismmis_initvars_init));
