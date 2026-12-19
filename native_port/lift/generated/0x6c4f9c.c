#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6c4f9c

/* gabrie2_initvars_init() */

extern "C" void gabrie2_initvars_init(void)

{
  *(uint32_t *)&DAT_00d535a4 = (uint32_t)(0);
  DAT_00d5358c = 0;
  *(uint32_t *)&DAT_00d53590 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d53594 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d53598 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d5359c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d535a0 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_gabrie2_initvars_init(0x5c4f9cUL, (void *)static_cast<void (*)()>(&gabrie2_initvars_init));
