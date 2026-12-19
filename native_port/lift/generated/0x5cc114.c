#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cc114

/* Staff_StfScr_initvars_init() */

extern "C" void Staff_StfScr_initvars_init(void)

{
  *(uint32_t *)&DAT_00d51e28 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51df4 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51df8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51e2c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51dfc = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51e00 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51e08 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51e04 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d51e10 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d51e18 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d51e20 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d51e24 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Staff_StfScr_initvars_init(0x4cc114UL, (void *)static_cast<void (*)()>(&Staff_StfScr_initvars_init));
