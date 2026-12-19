#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// VolatileTexture @ 0x3b87d0

void __thiscall thunk_0x3b87d0(VolatileTexture *self,Texture2D *param_1)

{
  lift_icall((void *)&PTR_VolatileTexture_00bafc78, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b87d0(0x2b87d0UL, (void *)static_cast<void (*)(VolatileTexture *, Texture2D *)>(&thunk_0x3b87d0));
