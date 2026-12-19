#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Mat4 @ 0x3ce8e0

void __thiscall thunk_0x3ce8e0(Mat4 *self)

{
  lift_icall((void *)&PTR__Mat4_00bbad00, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce8e0(0x2ce8e0UL, (void *)static_cast<void (*)(Mat4 *)>(&thunk_0x3ce8e0));
