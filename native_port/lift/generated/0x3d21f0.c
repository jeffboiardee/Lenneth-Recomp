#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TextureCache @ 0x3d21f0

void __thiscall thunk_0x3d21f0(TextureCache *self)

{
  lift_icall((void *)&PTR_TextureCache_00bbc988, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d21f0(0x2d21f0UL, (void *)static_cast<void (*)(TextureCache *)>(&thunk_0x3d21f0));
