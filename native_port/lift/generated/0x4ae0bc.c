#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetButtonList @ 0x4ae0bc

/* WindowManager_ButtonDataMgr_resetButtonList() */

void __thiscall WindowManager_ButtonDataMgr_resetButtonList(ButtonDataMgr *self)

{
  if (*(ScrollModule **)self != (ScrollModule *)0x0) {
    ScrollModule_resetButtonList(*(ScrollModule **)self);
    if (*(ScrollModule **)self != (ScrollModule *)0x0) {
      ScrollModule_setScrollBarAlpha(*(ScrollModule **)self,0.0);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_resetButtonList(0x3ae0bcUL, (void *)static_cast<void (*)(ButtonDataMgr *)>(&WindowManager_ButtonDataMgr_resetButtonList));
