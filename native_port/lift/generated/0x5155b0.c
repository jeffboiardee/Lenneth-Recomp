#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5155b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Camp_CmpSave_initvars_init() */

extern "C" void Camp_CmpSave_initvars_init(void)

{
  *(uint64_t *)&DAT_00d48bb0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d48bb8 = (uint64_t)(0);
  *(uint64_t *)&_DAT_00d48bc0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_Camp_CmpSave_initvars_init(0x4155b0UL, (void *)static_cast<void (*)()>(&Camp_CmpSave_initvars_init));
