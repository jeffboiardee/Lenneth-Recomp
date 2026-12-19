#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5faaa0

/* BtlAway_initvars_init() */

extern "C" void BtlAway_initvars_init(void)

{
  DAT_00d521b9 = 0;
  DAT_00d521b8 = 0;
  *(uint32_t *)&DAT_00d521c0 = (uint32_t)(0);
  DAT_00d521b4 = 0;
  *(uint32_t *)&DAT_00d521b0 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d521a8 = (uint64_t)(0);
  *(uint16_t *)&DAT_00d521bc = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_BtlAway_initvars_init(0x4faaa0UL, (void *)static_cast<void (*)()>(&BtlAway_initvars_init));
