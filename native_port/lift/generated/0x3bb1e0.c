#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// generateMipmap @ 0x3bb1e0

void __thiscall thunk_0x3bb1e0(Texture2D *self)

{
  lift_icall((void *)&PTR_generateMipmap_00bb1180, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb1e0(0x2bb1e0UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3bb1e0));
