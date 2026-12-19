#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAlphaTextureName @ 0x3c9170

void __thiscall thunk_0x3c9170(Texture2D *self)

{
  lift_icall((void *)&PTR_getAlphaTextureName_00bb8148, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c9170(0x2c9170UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3c9170));
