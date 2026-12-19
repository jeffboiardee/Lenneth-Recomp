#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTexture @ 0x3b6910

void __thiscall thunk_0x3b6910(TextureAtlas *self)

{
  lift_icall((void *)&PTR_getTexture_00baed18, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6910(0x2b6910UL, (void *)static_cast<void (*)(TextureAtlas *)>(&thunk_0x3b6910));
