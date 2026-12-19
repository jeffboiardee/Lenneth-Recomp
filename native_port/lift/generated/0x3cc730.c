#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Mat4 @ 0x3cc730

void __thiscall thunk_0x3cc730(Mat4 *self)

{
  lift_icall((void *)&PTR_Mat4_00bb9c28, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc730(0x2cc730UL, (void *)static_cast<void (*)(Mat4 *)>(&thunk_0x3cc730));
