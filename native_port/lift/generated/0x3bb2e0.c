#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeTexturesAtlas @ 0x3bb2e0

void __thiscall thunk_0x3bb2e0(FontAtlas *self)

{
  lift_icall((void *)&PTR_purgeTexturesAtlas_00bb1200, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb2e0(0x2bb2e0UL, (void *)static_cast<void (*)(FontAtlas *)>(&thunk_0x3bb2e0));
