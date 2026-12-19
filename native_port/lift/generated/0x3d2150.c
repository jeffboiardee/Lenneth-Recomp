#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restoreRenderState @ 0x3d2150

void __thiscall thunk_0x3d2150(RenderQueue *self)

{
  lift_icall((void *)&PTR_restoreRenderState_00bbc938, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2150(0x2d2150UL, (void *)static_cast<void (*)(RenderQueue *)>(&thunk_0x3d2150));
