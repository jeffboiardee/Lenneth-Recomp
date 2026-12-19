#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVertexAttribsFlags @ 0x3b89e0

void __thiscall thunk_0x3b89e0(GLProgramState *self)

{
  lift_icall((void *)&PTR_getVertexAttribsFlags_00bafd80, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b89e0(0x2b89e0UL, (void *)static_cast<void (*)(GLProgramState *)>(&thunk_0x3b89e0));
