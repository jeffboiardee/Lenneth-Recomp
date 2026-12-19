#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d2e8c

/* loki_initvars_init() */

extern "C" void loki_initvars_init(void)

{
  DAT_00d53730 = 0;
  *(uint64_t *)&DAT_00d53738 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_loki_initvars_init(0x5d2e8cUL, (void *)static_cast<void (*)()>(&loki_initvars_init));
