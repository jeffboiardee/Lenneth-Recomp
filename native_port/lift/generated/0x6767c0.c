#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6767c0

/* nanami_initvars_init() */

extern "C" void nanami_initvars_init(void)

{
  *(uint16_t *)&DAT_00d52c30 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_nanami_initvars_init(0x5767c0UL, (void *)static_cast<void (*)()>(&nanami_initvars_init));
