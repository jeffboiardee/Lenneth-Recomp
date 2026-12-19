#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addScrollBar @ 0x4ad684

/* WindowManager_ButtonDataMgr_addScrollBar() */

void __thiscall WindowManager_ButtonDataMgr_addScrollBar(ButtonDataMgr *self)

{
  uint uVar1;
  long *plVar2;
  
  if ((*(ScrollModule **)self == (ScrollModule *)0x0) ||
     (plVar2 = (long *)ScrollModule_getClipNode(*(ScrollModule **)self), plVar2 == (long *)0x0)) {
    return;
  }
  uVar1 = lift_icall((void *)(*plVar2 + 0x30), (void *)plVar2);
  ScrollModule_addScrollBar(*(ScrollModule **)self,uVar1,0.0);
  ScrollModule_setScrollBarAlpha(*(ScrollModule **)self,0.0);
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_addScrollBar(0x3ad684UL, (void *)static_cast<void (*)(ButtonDataMgr *)>(&WindowManager_ButtonDataMgr_addScrollBar));
