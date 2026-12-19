#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addImage @ 0x3d8800

void __thiscall
thunk_0x3d8800(TextureCache *self,Image *param_1,void *param_2)

{
  lift_icall((void *)&PTR_addImage_00bbfc90, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d8800(0x2d8800UL, (void *)static_cast<void (*)(TextureCache *, Image *, void *)>(&thunk_0x3d8800));
