#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3cd2e0

void __thiscall
thunk_0x3cd2e0(EventListenerCustom *self,void *param_1,function *param_2)

{
  lift_icall((void *)&PTR_init_00bba200, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd2e0(0x2cd2e0UL, (void *)static_cast<void (*)(EventListenerCustom *, void *, function *)>(&thunk_0x3cd2e0));
