#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawQuads @ 0x3d19c0

void __thiscall thunk_0x3d19c0(TextureAtlas *self)

{
  lift_icall((void *)&PTR_drawQuads_00bbc570, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d19c0(0x2d19c0UL, (void *)static_cast<void (*)(TextureAtlas *)>(&thunk_0x3d19c0));
