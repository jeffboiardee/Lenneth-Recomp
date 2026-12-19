#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x523a00

/* Camp_CmpSkill_initvars_init() */

extern "C" void Camp_CmpSkill_initvars_init(void)

{
  *(uint64_t *)&DAT_00d48d10 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_Camp_CmpSkill_initvars_init(0x423a00UL, (void *)static_cast<void (*)()>(&Camp_CmpSkill_initvars_init));
