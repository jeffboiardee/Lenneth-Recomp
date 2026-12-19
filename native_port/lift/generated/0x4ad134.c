#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTextColor @ 0x4ad134

/* WindowManager_BUTTON_DATA_setTextColor(unsigned int) */

void __thiscall WindowManager_BUTTON_DATA_setTextColor(BUTTON_DATA *self,uint param_1)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  
  uVar1 = param_1 >> 0x10 & 0xff;
  uVar2 = param_1 >> 8 & 0xff;
  if (((*(StInfoSSAE **)self != (StInfoSSAE *)0x0) &&
      (lVar3 = (decltype(lVar3))CSprSSBP_StInfoSSAE_GetFontLabel(*(StInfoSSAE **)self,0), lVar3 != 0)) &&
     (*(FLabel **)(lVar3 + 8) != (FLabel *)0x0)) {
    FLabel_setColor(*(FLabel **)(lVar3 + 8),uVar1,uVar2,param_1 & 0xff);
  }
  if (*(FLabel **)(((unsigned char *)self) + 0x28) == (FLabel *)0x0) {
    return;
  }
  FLabel_setColor(*(FLabel **)(((unsigned char *)self) + 0x28),uVar1,uVar2,param_1 & 0xff);
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_setTextColor(0x3ad134UL, (void *)static_cast<void (*)(BUTTON_DATA *, uint)>(&WindowManager_BUTTON_DATA_setTextColor));
