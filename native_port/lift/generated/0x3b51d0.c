#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawNumberOfQuads @ 0x3b51d0

void __thiscall
thunk_0x3b51d0(TextureAtlas *self,long param_1,long param_2)

{
  lift_icall((void *)&PTR_drawNumberOfQuads_00bae178, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b51d0(0x2b51d0UL, (void *)static_cast<void (*)(TextureAtlas *, long, long)>(&thunk_0x3b51d0));
