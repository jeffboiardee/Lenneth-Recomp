#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetDispMask @ 0x4db56c

/* xpLibgpu_SetDispMask(int) */

int xpLibgpu_SetDispMask(int param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_xpLibgpu_SetDispMask(0x3db56cUL, (void *)static_cast<int (*)(int)>(&xpLibgpu_SetDispMask));
