#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateDirtyFlagForSceneGraph @ 0x3c48d0

void __thiscall thunk_0x3c48d0(EventDispatcher *self)

{
  lift_icall((void *)&PTR_updateDirtyFlagForSceneGraph_00bb5cf8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c48d0(0x2c48d0UL, (void *)static_cast<void (*)(EventDispatcher *)>(&thunk_0x3c48d0));
