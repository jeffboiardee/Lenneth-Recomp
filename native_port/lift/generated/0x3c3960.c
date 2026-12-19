#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getContentSizeInPixels @ 0x3c3960

void __thiscall thunk_0x3c3960(Texture2D *self)

{
  lift_icall((void *)&PTR_getContentSizeInPixels_00bb5540, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3960(0x2c3960UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3c3960));
