#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindTextureN @ 0x3d12f0

void thunk_0x3d12f0(uint param_1,uint param_2,uint param_3)

{
  lift_icall((void *)&PTR_bindTextureN_00bbc208, param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d12f0(0x2d12f0UL, (void *)static_cast<void (*)(uint, uint, uint)>(&thunk_0x3d12f0));
