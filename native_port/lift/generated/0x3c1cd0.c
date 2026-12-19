#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// apply @ 0x3c1cd0

void __thiscall thunk_0x3c1cd0(VertexAttribValue *self)

{
  lift_icall((void *)&PTR_apply_00bb46f8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1cd0(0x2c1cd0UL, (void *)static_cast<void (*)(VertexAttribValue *)>(&thunk_0x3c1cd0));
