#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkScrollBarTouch @ 0x4b50c0

/* ScrollModule_checkScrollBarTouch(float, float) */

uint __thiscall ScrollModule_checkScrollBarTouch(ScrollModule *self,float param_1,float param_2)

{
  long lVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float local_70;
  float fStack_6c;
  alignas(8) unsigned char aRStack_68[0x10];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  fVar3 = (float)FSprite_getPositionX(*(FSprite **)(((unsigned char *)self) + 0x20));
  fVar4 = (float)FSprite_getPositionY(*(FSprite **)(((unsigned char *)self) + 0x20));
  fVar7 = *(float *)(((unsigned char *)self) + 200);
  fVar8 = *(float *)(((unsigned char *)self) + 0xac);
  fVar5 = (float)FSprite_getContentSizeWidth(*(FSprite **)(((unsigned char *)self) + 0x20));
  fVar6 = *(float *)(((unsigned char *)self) + 200);
  cocos2d_Rect_Rect((Rect *)aRStack_68,fVar3,fVar4 - fVar7 * (fVar7 / (fVar7 + fVar8)) * 0.9,fVar5,
                      fVar6 * (fVar6 / (fVar6 + *(float *)(((unsigned char *)self) + 0xac))) * 0.9);
                    /* try { // try from 004b5168 to 004b5173 has its CatchHandler @ 004b51a8 */
  local_70 = param_1;
  fStack_6c = param_2;
  uVar2 = (decltype(uVar2))cocos2d_Rect_containsPoint((Rect *)aRStack_68,(Vec2 *)&local_70);
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2 & 1;
}


static lift_fn_register lift_reg_ScrollModule_checkScrollBarTouch(0x3b50c0UL, (void *)static_cast<uint (*)(ScrollModule *, float, float)>(&ScrollModule_checkScrollBarTouch));
