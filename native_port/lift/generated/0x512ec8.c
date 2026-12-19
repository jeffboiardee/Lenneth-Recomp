#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x512ec8

/* Camp_CmpMain_initvars_init() */

extern "C" void Camp_CmpMain_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_Camp_CmpMain_initvars_init(0x412ec8UL, (void *)static_cast<void (*)()>(&Camp_CmpMain_initvars_init));
