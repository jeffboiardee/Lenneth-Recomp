#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x689990

/* yumeru_initvars_init() */

extern "C" void yumeru_initvars_init(void)

{
  *(uint16_t *)&DAT_00d52fa0 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_yumeru_initvars_init(0x589990UL, (void *)static_cast<void (*)()>(&yumeru_initvars_init));
