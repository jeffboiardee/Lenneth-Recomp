#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTexture @ 0x3cce00

void __thiscall
thunk_0x3cce00(TextureAtlas *self,Texture2D *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithTexture_00bb9f90, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cce00(0x2cce00UL, (void *)static_cast<void (*)(TextureAtlas *, Texture2D *, long)>(&thunk_0x3cce00));
