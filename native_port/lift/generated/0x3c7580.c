#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeTextureForKey @ 0x3c7580

void __thiscall thunk_0x3c7580(TextureCache *self,void *param_1)

{
  lift_icall((void *)&PTR_removeTextureForKey_00bb7350, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7580(0x2c7580UL, (void *)static_cast<void (*)(TextureCache *, void *)>(&thunk_0x3c7580));
