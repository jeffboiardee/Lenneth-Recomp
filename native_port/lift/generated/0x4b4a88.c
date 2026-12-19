#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// forceScrollTop @ 0x4b4a88

/* ScrollModule_forceScrollTop() */

void __thiscall ScrollModule_forceScrollTop(ScrollModule *self)

{
  bool bVar1;
  StInfoSSAE *this_00;
  FLabel *this_01;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  FSprite *this_02;
  ulong uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  lVar2 = *(long *)(((unsigned char *)self) + 0x48);
  fVar8 = *(float *)(((unsigned char *)self) + 0xdc);
  *(undefined4 *)(((unsigned char *)self) + 0xdc) = 0;
  if (*(long *)(((unsigned char *)self) + 0x50) != lVar2) {
    uVar3 = 0;
    uVar4 = 1;
    do {
      this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(lVar2 + uVar3 * 8));
      CSprSSBP_StInfoSSAE_SetPos(this_00,*(float *)(((unsigned char *)this_00) + 0x48),fVar8 + *(float *)(((unsigned char *)this_00) + 0x4c));
      lVar2 = *(long *)(((unsigned char *)self) + 0x48);
      bVar1 = uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x50) - lVar2 >> 3);
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    } while (bVar1);
  }
  lVar2 = *(long *)(((unsigned char *)self) + 0x60);
  if (*(long *)(((unsigned char *)self) + 0x68) != lVar2) {
    uVar3 = 1;
    uVar4 = 0;
    do {
      uVar5 = uVar3;
      this_02 = (FSprite *)(*(FSprite **)(lVar2 + uVar4 * 8));
      fVar6 = (float)FSprite_getPositionX(this_02);
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x68) - *(long *)(((unsigned char *)self) + 0x60) >> 3) <= uVar4) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      fVar7 = (float)FSprite_getPositionY(*(FSprite **)(*(long *)(((unsigned char *)self) + 0x60) + uVar4 * 8));
      FSprite_setPosition(this_02,fVar6,fVar7 - fVar8);
      lVar2 = *(long *)(((unsigned char *)self) + 0x60);
      uVar3 = (ulong)((int)uVar5 + 1);
      uVar4 = uVar5;
    } while (uVar5 < (ulong)(*(long *)(((unsigned char *)self) + 0x68) - lVar2 >> 3));
  }
  lVar2 = *(long *)(((unsigned char *)self) + 0x78);
  if (*(long *)(((unsigned char *)self) + 0x80) != lVar2) {
    uVar3 = 0;
    uVar4 = 1;
    do {
      this_01 = (FLabel *)(*(FLabel **)(lVar2 + uVar3 * 8));
      FLabel_setPosition(this_01,*(float *)(((unsigned char *)this_01) + 0x58),fVar8 + *(float *)(((unsigned char *)this_01) + 0x5c));
      lVar2 = *(long *)(((unsigned char *)self) + 0x78);
      bVar1 = uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x80) - lVar2 >> 3);
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    } while (bVar1);
  }
  if ((*(FSprite **)(((unsigned char *)self) + 0x20) == (FSprite *)0x0) || (*(long *)(((unsigned char *)self) + 0xa0) != 0)) {
    return;
  }
  fVar8 = *(float *)(((unsigned char *)self) + 200);
  *(float *)(((unsigned char *)self) + 0xac) = *(float *)(((unsigned char *)self) + 0xe0);
  FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                    (fVar8 * (fVar8 / (*(float *)(((unsigned char *)self) + 0xe0) + fVar8)) * 0.9) / 12.0);
  ScrollModule_setScrollBarPos(self,*(float *)(((unsigned char *)self) + 0xdc));
  return;
}


static lift_fn_register lift_reg_ScrollModule_forceScrollTop(0x3b4a88UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_forceScrollTop));
