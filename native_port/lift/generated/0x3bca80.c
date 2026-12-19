#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unbind @ 0x3bca80

void __thiscall thunk_0x3bca80(VertexAttribBinding *self)

{
  lift_icall((void *)&PTR_unbind_00bb1dd0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bca80(0x2bca80UL, (void *)static_cast<void (*)(VertexAttribBinding *)>(&thunk_0x3bca80));
