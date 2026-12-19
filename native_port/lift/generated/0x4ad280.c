#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4ad280

/* WindowManager_BUTTON_DATA_setVisible(bool) */

void __thiscall WindowManager_BUTTON_DATA_setVisible(BUTTON_DATA *self,bool param_1)

{
  if (*(StInfoSSAE **)self != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)self,param_1);
  }
  if (*(FSprite **)(((unsigned char *)self) + 0x10) != (FSprite *)0x0) {
    FSprite_setVisible(*(FSprite **)(((unsigned char *)self) + 0x10),param_1);
  }
  if (*(FSprite **)(((unsigned char *)self) + 0x18) != (FSprite *)0x0) {
    FSprite_setVisible(*(FSprite **)(((unsigned char *)self) + 0x18),param_1);
  }
  if (*(FSprite **)(((unsigned char *)self) + 0x20) != (FSprite *)0x0) {
    FSprite_setVisible(*(FSprite **)(((unsigned char *)self) + 0x20),param_1);
  }
  if (*(FLabel **)(((unsigned char *)self) + 0x28) == (FLabel *)0x0) {
    return;
  }
  FLabel_setVisible(*(FLabel **)(((unsigned char *)self) + 0x28),param_1);
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_setVisible(0x3ad280UL, (void *)static_cast<void (*)(BUTTON_DATA *, bool)>(&WindowManager_BUTTON_DATA_setVisible));
