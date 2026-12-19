#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TextureAtlas @ 0x3d2010

void __thiscall thunk_0x3d2010(TextureAtlas *self)

{
  lift_icall((void *)&PTR_TextureAtlas_00bbc898, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2010(0x2d2010UL, (void *)static_cast<void (*)(TextureAtlas *)>(&thunk_0x3d2010));
