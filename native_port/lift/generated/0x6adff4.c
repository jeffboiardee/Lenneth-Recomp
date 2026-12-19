#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6adff4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* drag_tw_initvars_init() */

extern "C" void drag_tw_initvars_init(void)

{
  uRam0000000000c11538 = 0x10000000100;
  _DAT_00c11530 = 0x10000000100;
  return;
}


static lift_fn_register lift_reg_drag_tw_initvars_init(0x5adff4UL, (void *)static_cast<void (*)()>(&drag_tw_initvars_init));
