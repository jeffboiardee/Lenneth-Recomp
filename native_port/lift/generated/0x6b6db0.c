#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6b6db0

/* evamp_initvars_init() */

extern "C" void evamp_initvars_init(void)

{
  *(uint32_t *)&DAT_00d53398 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d5339c = (uint64_t)(0);
  *(uint64_t *)&DAT_00d533a4 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d533ac = (uint64_t)(0);
  *(uint64_t *)&DAT_00d533b4 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_evamp_initvars_init(0x5b6db0UL, (void *)static_cast<void (*)()>(&evamp_initvars_init));
