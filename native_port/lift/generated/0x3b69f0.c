#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// processRenderCommand @ 0x3b69f0

void __thiscall thunk_0x3b69f0(Renderer *self,RenderCommand *param_1)

{
  lift_icall((void *)&PTR_processRenderCommand_00baed88, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b69f0(0x2b69f0UL, (void *)static_cast<void (*)(Renderer *, RenderCommand *)>(&thunk_0x3b69f0));
