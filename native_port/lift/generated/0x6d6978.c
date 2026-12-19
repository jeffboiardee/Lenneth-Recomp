#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d6978

/* mummy_initvars_init() */

extern "C" void mummy_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53760 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53768 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53770 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53778 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53780 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53788 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_mummy_initvars_init(0x5d6978UL, (void *)static_cast<void (*)()>(&mummy_initvars_init));
