#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ad0cc

/* demon_initvars_init() */

extern "C" void demon_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53198 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531a0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531a8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531b0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531b8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531c0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_demon_initvars_init(0x5ad0ccUL, (void *)static_cast<void (*)()>(&demon_initvars_init));
