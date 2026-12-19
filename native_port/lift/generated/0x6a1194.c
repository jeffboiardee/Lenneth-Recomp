#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6a1194

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stone_initvars_init() */

extern "C" void stone_initvars_init(void)

{
  _DAT_00c114b0 = (decltype(_DAT_00c114b0))lift_load(&DAT_00a185a8, 0, 8);
  DAT_00c114b8 = 0xc80100;
  return;
}


static lift_fn_register lift_reg_stone_initvars_init(0x5a1194UL, (void *)static_cast<void (*)()>(&stone_initvars_init));
