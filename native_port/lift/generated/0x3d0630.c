#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// hasPremultipliedAlpha @ 0x3d0630

void __thiscall thunk_0x3d0630(Texture2D *self)

{
  lift_icall((void *)&PTR_hasPremultipliedAlpha_00bbbba8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d0630(0x2d0630UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3d0630));
