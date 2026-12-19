#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a7620

/* bloods_initvars_init() */

extern "C" void bloods_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53068 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53070 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_bloods_initvars_init(0x5a7620UL, (void *)static_cast<void (*)()>(&bloods_initvars_init));
