#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6115d4

/* BtlItem_initvars_init() */

extern "C" void BtlItem_initvars_init(void)

{
  *(undefined2 *)lift_load(&PTR_fItemExtraUse_00bc2ff8, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_BtlItem_initvars_init(0x5115d4UL, (void *)static_cast<void (*)()>(&BtlItem_initvars_init));
