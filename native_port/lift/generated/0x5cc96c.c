#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cc96c

/* Staff_StfMain_initvars_init() */

extern "C" void Staff_StfMain_initvars_init(void)

{
  *(uint16_t *)&DAT_00d51e48 = (uint16_t)(0);
  DAT_00d51e38 = 0;
  *(uint64_t *)&DAT_00d51e50 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_Staff_StfMain_initvars_init(0x4cc96cUL, (void *)static_cast<void (*)()>(&Staff_StfMain_initvars_init));
