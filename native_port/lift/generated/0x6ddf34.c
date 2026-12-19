#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ddf34

/* Succub_initvars_init() */

extern "C" void Succub_initvars_init(void)

{
  DAT_00d53820 = 0;
  DAT_00d53828 = 0;
  return;
}


static lift_fn_register lift_reg_Succub_initvars_init(0x5ddf34UL, (void *)static_cast<void (*)()>(&Succub_initvars_init));
