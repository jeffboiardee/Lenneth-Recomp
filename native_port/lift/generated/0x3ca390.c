#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBOandVAO @ 0x3ca390

void __thiscall thunk_0x3ca390(TextureAtlas *self)

{
  lift_icall((void *)&PTR_setupVBOandVAO_00bb8a58, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca390(0x2ca390UL, (void *)static_cast<void (*)(TextureAtlas *)>(&thunk_0x3ca390));
