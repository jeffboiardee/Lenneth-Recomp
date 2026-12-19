#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBO @ 0x3c5b80

void __thiscall thunk_0x3c5b80(TextureAtlas *self)

{
  lift_icall((void *)&PTR_setupVBO_00bb6650, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5b80(0x2c5b80UL, (void *)static_cast<void (*)(TextureAtlas *)>(&thunk_0x3c5b80));
