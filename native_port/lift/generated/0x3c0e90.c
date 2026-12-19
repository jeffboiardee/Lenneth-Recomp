#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inverse @ 0x3c0e90

void __thiscall thunk_0x3c0e90(Mat4 *self)

{
  lift_icall((void *)&PTR_inverse_00bb3fd8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0e90(0x2c0e90UL, (void *)static_cast<void (*)(Mat4 *)>(&thunk_0x3c0e90));
