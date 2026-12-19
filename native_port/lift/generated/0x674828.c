#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x674828

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* lawfa_initvars_init() */

extern "C" void lawfa_initvars_init(void)

{
  *(uint32_t *)&DAT_00d52b78 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b7c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b80 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b84 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b88 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b8c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b90 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52b94 = (uint32_t)(0);
  *(uint64_t *)&_DAT_00d52b98 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d52ba0 = (uint32_t)(0);
  *(uint64_t *)&_DAT_00d52ba4 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d52bac = (uint32_t)(0);
  *(uint64_t *)&_DAT_00d52bb0 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d52bb8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52bbc = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52bc0 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52bc4 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_lawfa_initvars_init(0x574828UL, (void *)static_cast<void (*)()>(&lawfa_initvars_init));
