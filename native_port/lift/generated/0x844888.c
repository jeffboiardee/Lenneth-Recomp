#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEnabled @ 0x844888

/* cocos2d_EventDispatcher_setEnabled(bool) */

void __thiscall cocos2d_EventDispatcher_setEnabled(EventDispatcher *self,bool param_1)

{
  ((byte *)self)[0x124] = (byte)param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_setEnabled(0x744888UL, (void *)static_cast<void (*)(EventDispatcher *, bool)>(&cocos2d_EventDispatcher_setEnabled));
