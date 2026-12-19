#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Texture2D @ 0x3d0070

void __thiscall thunk_0x3d0070(Texture2D *self)

{
  lift_icall((void *)&PTR_Texture2D_00bbb8c8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d0070(0x2d0070UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3d0070));
