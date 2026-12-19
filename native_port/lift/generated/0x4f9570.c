#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FClearOTag @ 0x4f9570

/* FClearOTag(unsigned long*, int) */

undefined8 FClearOTag(ulong *param_1,int param_2)

{
  xpLibgpu_ClearOTag(param_1,param_2);
  return 0;
}


static lift_fn_register lift_reg_FClearOTag(0x3f9570UL, (void *)static_cast<undefined8 (*)(ulong *, int)>(&FClearOTag));
