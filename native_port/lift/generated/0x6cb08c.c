#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6cb08c

/* harpy_initvars_init() */

extern "C" void harpy_initvars_init(void)

{
  *(uint64_t *)&DAT_00d535e8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d535f0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d535f8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53600 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53608 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53610 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_harpy_initvars_init(0x5cb08cUL, (void *)static_cast<void (*)()>(&harpy_initvars_init));
