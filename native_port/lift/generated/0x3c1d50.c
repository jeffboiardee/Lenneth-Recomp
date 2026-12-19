#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addEventListenerWithFixedPriority @ 0x3c1d50

void __thiscall
thunk_0x3c1d50(EventDispatcher *self,EventListener *param_1,int param_2)

{
  lift_icall((void *)&PTR_addEventListenerWithFixedPriority_00bb4738, self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1d50(0x2c1d50UL, (void *)static_cast<void (*)(EventDispatcher *, EventListener *, int)>(&thunk_0x3c1d50));
