#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5220e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Camp_CmpParty_initvars_init() */

extern "C" void Camp_CmpParty_initvars_init(void)

{
  *(uint32_t *)&_DAT_00d48bf4 = (uint32_t)(0);
  *(uint16_t *)&DAT_00d48bf8 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_Camp_CmpParty_initvars_init(0x4220e4UL, (void *)static_cast<void (*)()>(&Camp_CmpParty_initvars_init));
