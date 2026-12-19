#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x4ad1b4

/* WindowManager_BUTTON_DATA_clear() */

void __thiscall WindowManager_BUTTON_DATA_clear(BUTTON_DATA *self)

{
  FSprite *pFVar1;
  FLabel *this_00;
  
  pFVar1 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x10));
  if (pFVar1 != (FSprite *)0x0) {
    FSprite_dtor(pFVar1);
    lift_delete(pFVar1);
  }
  pFVar1 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x18));
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  if (pFVar1 != (FSprite *)0x0) {
    FSprite_dtor(pFVar1);
    lift_delete(pFVar1);
  }
  pFVar1 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x20));
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  if (pFVar1 != (FSprite *)0x0) {
    FSprite_dtor(pFVar1);
    lift_delete(pFVar1);
  }
  this_00 = (FLabel *)(*(FLabel **)(((unsigned char *)self) + 0x28));
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  if (this_00 != (FLabel *)0x0) {
    FLabel_dtor(this_00);
    lift_delete(this_00);
  }
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_clear(0x3ad1b4UL, (void *)static_cast<void (*)(BUTTON_DATA *)>(&WindowManager_BUTTON_DATA_clear));
