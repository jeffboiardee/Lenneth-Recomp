#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6bcea0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* fry2_initvars_init() */

extern "C" void fry2_initvars_init(void)

{
  DAT_00d53490 = 0;
  DAT_00d53498 = 0;
  DAT_00d534a0 = 0;
  uRam0000000000c115e8 = (decltype(uRam0000000000c115e8))lift_load(&_UNK_00a19788, 0, 8);
  _DAT_00c115e0 = (decltype(_DAT_00c115e0))lift_load(&_DAT_00a19780, 0, 8);
  DAT_00c115f0 = (decltype(lift_load_arg(&DAT_00c115f0)))lift_load(&DAT_00a19790, 0, 8);
  return;
}


static lift_fn_register lift_reg_fry2_initvars_init(0x5bcea0UL, (void *)static_cast<void (*)()>(&fry2_initvars_init));
