#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollBarAlpha @ 0x4b5030

/* ScrollModule_setScrollBarAlpha(float) */

void __thiscall ScrollModule_setScrollBarAlpha(ScrollModule *self,float param_1)

{
  uchar uVar1;
  
  if (*(float *)(((unsigned char *)self) + 0xec) != param_1) {
    *(float *)(((unsigned char *)self) + 0xec) = param_1;
    if (*(FSprite **)self != (FSprite *)0x0) {
      uVar1 = (uchar)(int)(param_1 * 255.0);
      FSprite_setOpacity(*(FSprite **)self,uVar1);
      FSprite_setOpacity(*(FSprite **)(((unsigned char *)self) + 8),uVar1);
      FSprite_setOpacity(*(FSprite **)(((unsigned char *)self) + 0x10),uVar1);
      FSprite_setOpacity(*(FSprite **)(((unsigned char *)self) + 0x18),uVar1);
      FSprite_setOpacity(*(FSprite **)(((unsigned char *)self) + 0x20),uVar1);
      FSprite_setOpacity(*(FSprite **)(((unsigned char *)self) + 0x28),uVar1);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_setScrollBarAlpha(0x3b5030UL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_setScrollBarAlpha));
