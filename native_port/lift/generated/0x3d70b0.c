#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getName @ 0x3d70b0

void __thiscall thunk_0x3d70b0(Texture2D *self)

{
  lift_icall((void *)&PTR_getName_00bbf0e8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d70b0(0x2d70b0UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3d70b0));
