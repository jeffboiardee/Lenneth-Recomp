#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollBar @ 0x4ae09c

/* WindowManager_ButtonDataMgr_setScrollBar(bool) */

void __thiscall WindowManager_ButtonDataMgr_setScrollBar(ButtonDataMgr *self,bool param_1)

{
  float fVar1;
  
  if (*(ScrollModule **)self == (ScrollModule *)0x0) {
    return;
  }
  fVar1 = 1.0;
  if (!param_1) {
    fVar1 = 0.0;
  }
  ScrollModule_setScrollBarAlpha(*(ScrollModule **)self,fVar1);
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_setScrollBar(0x3ae09cUL, (void *)static_cast<void (*)(ButtonDataMgr *, bool)>(&WindowManager_ButtonDataMgr_setScrollBar));
