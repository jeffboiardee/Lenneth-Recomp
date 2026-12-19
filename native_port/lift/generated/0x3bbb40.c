#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVertexAttrib @ 0x3bbb40

void __thiscall thunk_0x3bbb40(GLProgram *self,void *param_1)

{
  lift_icall((void *)&PTR_getVertexAttrib_00bb1630, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bbb40(0x2bbb40UL, (void *)static_cast<void (*)(GLProgram *, void *)>(&thunk_0x3bbb40));
