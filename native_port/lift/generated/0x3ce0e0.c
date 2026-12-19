#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImage @ 0x3ce0e0

void __thiscall thunk_0x3ce0e0(Texture2D *self,Image *param_1)

{
  lift_icall((void *)&PTR_initWithImage_00bba900, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce0e0(0x2ce0e0UL, (void *)static_cast<void (*)(Texture2D *, Image *)>(&thunk_0x3ce0e0));
