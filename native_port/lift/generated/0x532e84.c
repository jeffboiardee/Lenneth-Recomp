#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x532e84

/* Field_Scenario_initvars_init() */

extern "C" void Field_Scenario_initvars_init(void)

{
  *(uint64_t *)&DAT_00d48d58 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d48d60 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_Scenario_initvars_init(0x432e84UL, (void *)static_cast<void (*)()>(&Field_Scenario_initvars_init));
