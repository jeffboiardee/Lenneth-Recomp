#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visitRenderQueue @ 0x3cd480

void __thiscall thunk_0x3cd480(Renderer *self,RenderQueue *param_1)

{
  lift_icall((void *)&PTR_visitRenderQueue_00bba2d0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd480(0x2cd480UL, (void *)static_cast<void (*)(Renderer *, RenderQueue *)>(&thunk_0x3cd480));
