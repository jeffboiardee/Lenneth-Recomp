#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x67eacc

/* val_a_initvars_init() */

extern "C" void val_a_initvars_init(void)

{
  *(uint32_t *)&DAT_00d52c88 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_val_a_initvars_init(0x57eaccUL, (void *)static_cast<void (*)()>(&val_a_initvars_init));
