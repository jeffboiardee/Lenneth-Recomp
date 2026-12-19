#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x65df48

/* burams_initvars_init() */

extern "C" void burams_initvars_init(void)

{
  DAT_00d52928 = 0;
  *(uint32_t *)&DAT_00d5292c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52930 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_burams_initvars_init(0x55df48UL, (void *)static_cast<void (*)()>(&burams_initvars_init));
