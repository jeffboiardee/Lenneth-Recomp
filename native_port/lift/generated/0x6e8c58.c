#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e8c58

/* Title_TitFirst_initvars_init() */

extern "C" void Title_TitFirst_initvars_init(void)

{
  *(uint32_t *)&DAT_00d539f0 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Title_TitFirst_initvars_init(0x5e8c58UL, (void *)static_cast<void (*)()>(&Title_TitFirst_initvars_init));
