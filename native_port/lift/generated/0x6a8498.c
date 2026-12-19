#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a8498

/* bms2_initvars_init() */

extern "C" void bms2_initvars_init(void)

{
  DAT_00d53080 = 0;
  *(uint32_t *)&DAT_00d53084 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d53088 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_bms2_initvars_init(0x5a8498UL, (void *)static_cast<void (*)()>(&bms2_initvars_init));
