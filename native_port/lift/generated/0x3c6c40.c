#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transpose @ 0x3c6c40

void __thiscall thunk_0x3c6c40(Mat4 *self)

{
  lift_icall((void *)&PTR_transpose_00bb6eb0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6c40(0x2c6c40UL, (void *)static_cast<void (*)(Mat4 *)>(&thunk_0x3c6c40));
