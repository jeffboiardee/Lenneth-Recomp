#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resumeEventListenersForTarget @ 0x3d00b0

void __thiscall
thunk_0x3d00b0(EventDispatcher *self,Node *param_1,bool param_2)

{
  lift_icall((void *)&PTR_resumeEventListenersForTarget_00bbb8e8, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d00b0(0x2d00b0UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, bool)>(&thunk_0x3d00b0));
