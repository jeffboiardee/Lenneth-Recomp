#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4adfe4

/* WindowManager_ButtonDataMgr_setVisible(bool) */

void __thiscall WindowManager_ButtonDataMgr_setVisible(ButtonDataMgr *self,bool param_1)

{
  bool bVar1;
  ScrollModule *this_00;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  float fVar5;
  
  this_00 = (ScrollModule *)(*(ScrollModule **)self);
  if (this_00 == (ScrollModule *)0x0) {
    return;
  }
  lVar2 = *(long *)(((unsigned char *)self) + 8);
  if (*(long *)(((unsigned char *)self) + 0x10) != lVar2) {
    uVar3 = 0;
    uVar4 = 1;
    do {
      WindowManager_BUTTON_DATA_setVisible((BUTTON_DATA *)(lVar2 + uVar3 * 0x48),param_1);
      lVar2 = *(long *)(((unsigned char *)self) + 8);
      bVar1 = uVar4 < (ulong)((*(long *)(((unsigned char *)self) + 0x10) - lVar2 >> 3) * -0x71c71c71c71c71c7);
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    } while (bVar1);
    this_00 = (ScrollModule *)(*(ScrollModule **)self);
    if (this_00 == (ScrollModule *)0x0) {
      return;
    }
  }
  fVar5 = 1.0;
  if (!param_1) {
    fVar5 = 0.0;
  }
  ScrollModule_setScrollBarAlpha(this_00,fVar5);
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_setVisible(0x3adfe4UL, (void *)static_cast<void (*)(ButtonDataMgr *, bool)>(&WindowManager_ButtonDataMgr_setVisible));
