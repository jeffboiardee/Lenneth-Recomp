#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x66f8cc

/* jelard_initvars_init() */

extern "C" void jelard_initvars_init(void)

{
  DAT_00d52b18 = 0;
  *(uint64_t *)&DAT_00d52b20 = (uint64_t)(0);
  DAT_00d52b28 = 0;
  DAT_00d52b2c = 0;
  return;
}


static lift_fn_register lift_reg_jelard_initvars_init(0x56f8ccUL, (void *)static_cast<void (*)()>(&jelard_initvars_init));
