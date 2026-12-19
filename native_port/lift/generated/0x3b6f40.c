#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDirtyForNode @ 0x3b6f40

void __thiscall thunk_0x3b6f40(EventDispatcher *self,Node *param_1)

{
  lift_icall((void *)&PTR_setDirtyForNode_00baf030, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6f40(0x2b6f40UL, (void *)static_cast<void (*)(EventDispatcher *, Node *)>(&thunk_0x3b6f40));
