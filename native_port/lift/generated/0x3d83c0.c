#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTexture @ 0x3d83c0

void __thiscall
thunk_0x3d83c0(AtlasNode *self,Texture2D *param_1,int param_2,int param_3,int param_4)

{
  lift_icall((void *)&PTR_initWithTexture_00bbfa70, self,param_1,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d83c0(0x2d83c0UL, (void *)static_cast<void (*)(AtlasNode *, Texture2D *, int, int, int)>(&thunk_0x3d83c0));
