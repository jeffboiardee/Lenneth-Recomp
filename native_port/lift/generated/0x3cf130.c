#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// sortEventListenersOfSceneGraphPriority @ 0x3cf130

void __thiscall
thunk_0x3cf130(EventDispatcher *self,void *param_1,Node *param_2)

{
  lift_icall((void *)&PTR_sortEventListenersOfSceneGraphPriority_00bbb128, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf130(0x2cf130UL, (void *)static_cast<void (*)(EventDispatcher *, void *, Node *)>(&thunk_0x3cf130));
