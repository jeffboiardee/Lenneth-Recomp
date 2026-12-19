#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEnabled @ 0x3bcc50

void __thiscall thunk_0x3bcc50(EventDispatcher *self,bool param_1)

{
  lift_icall((void *)&PTR_setEnabled_00bb1eb8, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bcc50(0x2bcc50UL, (void *)static_cast<void (*)(EventDispatcher *, bool)>(&thunk_0x3bcc50));
