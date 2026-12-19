#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addSpriteDataAndCalcMaxHightAncTopLeft @ 0x4b47a8

/* ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(FSprite*) */

void __thiscall
ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(ScrollModule *self,FSprite *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  FSprite *local_40;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x68));
  local_40 = (FSprite *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x70)) {
    lift_vector_push_back<FSprite*>((void *)(((unsigned char *)self) + 0x60),&local_40);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x68) = puVar1 + 1;
  }
  fVar3 = (float)FSprite_getPositionY(local_40);
  fVar4 = (float)FSprite_getTotalSizeHeight(local_40);
  fVar5 = *(float *)(((unsigned char *)self) + 200);
  fVar4 = (719.0 - fVar3) + fVar4;
  fVar3 = (719.0 - *(float *)(((unsigned char *)self) + 0xc0)) + fVar5 * 0.5;
  if ((fVar3 < fVar4) && (fVar4 = fVar4 - fVar3, *(float *)(((unsigned char *)self) + 0xe0) < fVar4)) {
    *(float *)(((unsigned char *)self) + 0xe0) = fVar4;
    if ((*(FSprite **)(((unsigned char *)self) + 0x20) != (FSprite *)0x0) && (*(long *)(((unsigned char *)self) + 0xa0) == 0)) {
      *(float *)(((unsigned char *)self) + 0xac) = fVar4;
      FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                        (fVar5 * (fVar5 / (fVar5 + fVar4)) * 0.9) / 12.0);
      ScrollModule_setScrollBarPos(self,*(float *)(((unsigned char *)self) + 0xdc));
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(0x3b47a8UL, (void *)static_cast<void (*)(ScrollModule *, FSprite *)>(&ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft));
