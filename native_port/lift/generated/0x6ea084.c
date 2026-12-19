#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ea084

/* Title_TitLoad_initvars_init() */

extern "C" void Title_TitLoad_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53a00 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53a08 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53a10 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_Title_TitLoad_initvars_init(0x5ea084UL, (void *)static_cast<void (*)()>(&Title_TitLoad_initvars_init));
