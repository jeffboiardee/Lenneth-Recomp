#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6da208

/* necro_initvars_init() */

extern "C" void necro_initvars_init(void)

{
  *(uint64_t *)&DAT_00d537b0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_necro_initvars_init(0x5da208UL, (void *)static_cast<void (*)()>(&necro_initvars_init));
