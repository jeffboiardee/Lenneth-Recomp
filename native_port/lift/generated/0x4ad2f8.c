#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTextAlpha @ 0x4ad2f8

/* WindowManager_BUTTON_DATA_setTextAlpha(int) */

void __thiscall WindowManager_BUTTON_DATA_setTextAlpha(BUTTON_DATA *self,int param_1)

{
  long lVar1;
  
  if (((*(StInfoSSAE **)self != (StInfoSSAE *)0x0) &&
      (lVar1 = (decltype(lVar1))CSprSSBP_StInfoSSAE_GetFontLabel(*(StInfoSSAE **)self,0), lVar1 != 0)) &&
     (*(FLabel **)(lVar1 + 8) != (FLabel *)0x0)) {
    FLabel_setAlpha(*(FLabel **)(lVar1 + 8),param_1);
  }
  if (*(FLabel **)(((unsigned char *)self) + 0x28) == (FLabel *)0x0) {
    return;
  }
  FLabel_setAlpha(*(FLabel **)(((unsigned char *)self) + 0x28),param_1);
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_setTextAlpha(0x3ad2f8UL, (void *)static_cast<void (*)(BUTTON_DATA *, int)>(&WindowManager_BUTTON_DATA_setTextAlpha));
