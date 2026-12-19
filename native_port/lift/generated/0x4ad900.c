#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTextAlpha @ 0x4ad900

/* WindowManager_ButtonDataMgr_setTextAlpha(int, int) */

void __thiscall
WindowManager_ButtonDataMgr_setTextAlpha(ButtonDataMgr *self,int param_1,int param_2)

{
  long lVar1;
  StInfoSSAE *this_00;
  long lVar2;
  FLabel *this_01;
  
  if ((*(long *)self != 0) &&
     (lVar1 = *(long *)(((unsigned char *)self) + 8),
     (ulong)(uint)param_1 < (ulong)((*(long *)(((unsigned char *)self) + 0x10) - lVar1 >> 3) * -0x71c71c71c71c71c7))) {
    this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(lVar1 + (long)param_1 * 0x48));
    if ((this_00 != (StInfoSSAE *)0x0) &&
       ((lVar2 = (decltype(lVar2))CSprSSBP_StInfoSSAE_GetFontLabel(this_00,0), lVar2 != 0 &&
        (*(FLabel **)(lVar2 + 8) != (FLabel *)0x0)))) {
      FLabel_setAlpha(*(FLabel **)(lVar2 + 8),param_2);
    }
    this_01 = (FLabel *)(*(FLabel **)(lVar1 + (long)param_1 * 0x48 + 0x28));
    if (this_01 != (FLabel *)0x0) {
      FLabel_setAlpha(this_01,param_2);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_setTextAlpha(0x3ad900UL, (void *)static_cast<void (*)(ButtonDataMgr *, int, int)>(&WindowManager_ButtonDataMgr_setTextAlpha));
