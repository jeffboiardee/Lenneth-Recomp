#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d4dcc

/* mando_initvars_init() */

extern "C" void mando_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53748 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53750 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_mando_initvars_init(0x5d4dccUL, (void *)static_cast<void (*)()>(&mando_initvars_init));
