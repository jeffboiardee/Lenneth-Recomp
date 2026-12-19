#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visitTarget @ 0x3c3600

void __thiscall
thunk_0x3c3600(EventDispatcher *self,Node *param_1,bool param_2)

{
  lift_icall((void *)&PTR_visitTarget_00bb5390, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3600(0x2c3600UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, bool)>(&thunk_0x3c3600));
