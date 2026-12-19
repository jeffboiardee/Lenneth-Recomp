#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6b3ad0

/* early2_initvars_init() */

extern "C" void early2_initvars_init(void)

{
  *(uint64_t *)&DAT_00d531f0 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d531f8 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d53200 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d53208 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d53210 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d53218 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d53220 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d53228 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d53230 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d53238 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d5323c = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_early2_initvars_init(0x5b3ad0UL, (void *)static_cast<void (*)()>(&early2_initvars_init));
