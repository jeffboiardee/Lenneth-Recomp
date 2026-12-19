#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x678dd0

/* reselia_initvars_init() */

extern "C" void reselia_initvars_init(void)

{
  *(uint16_t *)&DAT_00d52c40 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_reselia_initvars_init(0x578dd0UL, (void *)static_cast<void (*)()>(&reselia_initvars_init));
