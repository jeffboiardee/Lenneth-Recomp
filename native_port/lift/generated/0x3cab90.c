#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchEvent @ 0x3cab90

void __thiscall lift_c_cocos2d_EventDispatcher_dispatchEvent__0x3cab90(EventDispatcher *self,Event *param_1);
void __thiscall lift_c_cocos2d_EventDispatcher_dispatchEvent__0x3cab90(EventDispatcher *self,Event *param_1)

{
  lift_icall((void *)&PTR_dispatchEvent_00bb8e58, self, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_EventDispatcher_dispatchEvent__0x3cab90(0x2cab90UL, reinterpret_cast<void *>(&lift_c_cocos2d_EventDispatcher_dispatchEvent__0x3cab90));
