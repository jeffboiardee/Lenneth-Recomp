#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchCustomEvent @ 0x843d1c

/* cocos2d_EventDispatcher_dispatchCustomEvent(lift_string const&, void*) */

void __thiscall
cocos2d_EventDispatcher_dispatchCustomEvent(EventDispatcher *self,void *param_1,void *param_2)

{
  long lVar1;
  undefined *local_78 [4];
  void *local_58;
  byte local_50;
  void *local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_EventCustom_EventCustom((EventCustom *)local_78,param_1);
                    /* try { // try from 00843d50 to 00843d5b has its CatchHandler @ 00843dac */
  local_58 = param_2;
  cocos2d_EventDispatcher_dispatchEvent(self,(Event *)local_78);
  local_78[0] = (*(unsigned char **)&PTR_vtable_00bc43c0) + 0x10;
  if ((local_50 & 1) != 0) {
    lift_delete(local_40);
  }
  cocos2d_Event_dtor((Event *)local_78);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_dispatchCustomEvent(0x743d1cUL, (void *)static_cast<void (*)(EventDispatcher *, void *, void *)>(&cocos2d_EventDispatcher_dispatchCustomEvent));
