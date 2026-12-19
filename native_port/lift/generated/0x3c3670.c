#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releaseGLTexture @ 0x3c3670

void __thiscall thunk_0x3c3670(Texture2D *self)

{
  lift_icall((void *)&PTR_releaseGLTexture_00bb53c8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3670(0x2c3670UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3c3670));
