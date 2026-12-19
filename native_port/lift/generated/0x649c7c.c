#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x649c7c

/* BtlInit_initvars_init() */

extern "C" void BtlInit_initvars_init(void)

{
  *(uint64_t *)&DAT_00d52888 = (uint64_t)(0);
  DAT_00d52884 = 0;
  *(uint32_t *)&DAT_00d52880 = (uint32_t)(0);
  *(uint32_t *)&DAT_00c0fef8 = (uint32_t)(0xffffffff);
  return;
}


static lift_fn_register lift_reg_BtlInit_initvars_init(0x549c7cUL, (void *)static_cast<void (*)()>(&BtlInit_initvars_init));
