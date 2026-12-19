#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetGuMemory @ 0x4ebc30

/* xpLibgpu_GetGuMemory(unsigned int) */

long xpLibgpu_GetGuMemory(uint param_1)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))lift_load(&DAT_00c26110, 0, 8);
  *(uint64_t *)&DAT_00c26110 = (uint64_t)(lift_load(&DAT_00c26110, 0, 8) + ((ulong)param_1 + 0xf & 0x1fffffff0));
  return lVar1;
}


static lift_fn_register lift_reg_xpLibgpu_GetGuMemory(0x3ebc30UL, (void *)static_cast<long (*)(uint)>(&xpLibgpu_GetGuMemory));
