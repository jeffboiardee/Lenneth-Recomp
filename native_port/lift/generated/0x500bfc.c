#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x500bfc

/* Camp_CmpAbi_initvars_init() */

extern "C" void Camp_CmpAbi_initvars_init(void)

{
  *(uint64_t *)&DAT_00d47cf0 = (uint64_t)(0);
  DAT_00d47cf8 = 0;
  return;
}


static lift_fn_register lift_reg_Camp_CmpAbi_initvars_init(0x400bfcUL, (void *)static_cast<void (*)()>(&Camp_CmpAbi_initvars_init));
