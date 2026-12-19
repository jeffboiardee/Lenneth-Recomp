#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6da478

/* res2_initvars_init() */

extern "C" void res2_initvars_init(void)

{
  *(uint16_t *)&DAT_00d537c0 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_res2_initvars_init(0x5da478UL, (void *)static_cast<void (*)()>(&res2_initvars_init));
