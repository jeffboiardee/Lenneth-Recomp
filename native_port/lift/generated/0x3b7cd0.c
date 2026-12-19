#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// renderScene @ 0x3b7cd0

void __thiscall thunk_0x3b7cd0(GLView *self,Scene *param_1,Renderer *param_2)

{
  lift_icall((void *)&PTR_renderScene_00baf6f8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7cd0(0x2b7cd0UL, (void *)static_cast<void (*)(GLView *, Scene *, Renderer *)>(&thunk_0x3b7cd0));
