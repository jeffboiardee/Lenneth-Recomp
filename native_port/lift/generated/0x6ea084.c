#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ea084

/* Title_TitLoad_initvars_init() */

extern "C" void Title_TitLoad_initvars_init(void)

{
  DAT_00d53a00 = 0;
  DAT_00d53a08 = 0;
  DAT_00d53a10 = 0;
  return;
}


static lift_fn_register lift_reg_Title_TitLoad_initvars_init(0x5ea084UL, (void *)static_cast<void (*)()>(&Title_TitLoad_initvars_init));
