#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUpdateAlpha @ 0x4ad9a8

/* WindowManager_ButtonDataMgr_setUpdateAlpha(int) */

void __thiscall WindowManager_ButtonDataMgr_setUpdateAlpha(ButtonDataMgr *self,int param_1)

{
  long lVar1;
  int iVar2;
  ulong uVar3;
  ulong uVar4;
  StInfoSSAE *this_00;
  long lVar5;
  FLabel *this_01;
  long lVar6;
  
  lVar1 = *(long *)(((unsigned char *)self) + 8);
  lVar5 = *(long *)(((unsigned char *)self) + 0x10);
  if (lVar5 != lVar1) {
    lVar6 = *(long *)self;
    uVar3 = 0;
    uVar4 = 1;
    while( true ) {
      if ((lVar6 != 0) && (uVar3 < (ulong)((lVar5 - lVar1 >> 3) * -0x71c71c71c71c71c7))) {
        iVar2 = (int)uVar4 + -1;
        this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(lVar1 + (long)iVar2 * 0x48));
        if ((this_00 != (StInfoSSAE *)0x0) &&
           ((lVar5 = (decltype(lVar5))CSprSSBP_StInfoSSAE_GetFontLabel(this_00,0), lVar5 != 0 &&
            (*(FLabel **)(lVar5 + 8) != (FLabel *)0x0)))) {
          FLabel_setAlpha(*(FLabel **)(lVar5 + 8),param_1);
        }
        this_01 = (FLabel *)(*(FLabel **)(lVar1 + (long)iVar2 * 0x48 + 0x28));
        if (this_01 != (FLabel *)0x0) {
          FLabel_setAlpha(this_01,param_1);
        }
      }
      lVar1 = *(long *)(((unsigned char *)self) + 8);
      lVar5 = *(long *)(((unsigned char *)self) + 0x10);
      if ((ulong)((lVar5 - lVar1 >> 3) * -0x71c71c71c71c71c7) <= uVar4) break;
      lVar6 = *(long *)self;
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    }
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_setUpdateAlpha(0x3ad9a8UL, (void *)static_cast<void (*)(ButtonDataMgr *, int)>(&WindowManager_ButtonDataMgr_setUpdateAlpha));
