#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x67658c

/* melty_initvars_init() */

extern "C" void melty_initvars_init(void)

{
  *(uint64_t *)&DAT_00d52c10 = (uint64_t)(0);
  DAT_00d52c18 = 0;
  DAT_00d52c1c = 0;
  DAT_00d52c20 = 0;
  DAT_00d52c24 = 0;
  return;
}


static lift_fn_register lift_reg_melty_initvars_init(0x57658cUL, (void *)static_cast<void (*)()>(&melty_initvars_init));
