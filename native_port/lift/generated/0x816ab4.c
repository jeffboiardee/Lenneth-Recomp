#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSpriteFrame @ 0x816ab4

/* cocos2d_Sprite_getSpriteFrame() const */

void __thiscall cocos2d_Sprite_getSpriteFrame(Sprite *self)

{
  unsigned char SVar1;
  long lVar2;
  long lVar3;
  Texture2D *pTVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  alignas(8) unsigned char aSStack_78[0x8];
  float local_70;
  float fStack_6c;
  alignas(8) unsigned char aRStack_68[0x10];
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x338) == 0) {
    pTVar4 = (Texture2D *)(*(Texture2D **)(((unsigned char *)self) + 0x330));
    fVar8 = *(float *)(((unsigned char *)self) + 0x3d8);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    fVar5 = *(float *)(lVar3 + 0x188);
    fVar9 = *(float *)(((unsigned char *)self) + 0x3dc);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    fVar6 = *(float *)(lVar3 + 0x188);
    fVar10 = *(float *)(((unsigned char *)self) + 0x3e0);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    fVar7 = *(float *)(lVar3 + 0x188);
    fVar11 = *(float *)(((unsigned char *)self) + 0x3e4);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    cocos2d_Rect_Rect((Rect *)aRStack_68,fVar8 * fVar5,fVar9 * fVar6,fVar10 * fVar7,
               fVar11 * *(float *)(lVar3 + 0x188));
    SVar1 = ((unsigned char *)self)[1000];
    fVar5 = *(float *)(((unsigned char *)self) + 0x3fc);
                    /* try { // try from 00816b48 to 00816b57 has its CatchHandler @ 00816bdc */
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    fVar6 = *(float *)(lVar3 + 0x188);
    fVar7 = *(float *)(((unsigned char *)self) + 0x400);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    local_70 = fVar5 * fVar6;
    fStack_6c = fVar7 * *(float *)(lVar3 + 0x188);
    fVar5 = *(float *)(((unsigned char *)self) + 0x68);
                    /* try { // try from 00816b6c to 00816bab has its CatchHandler @ 00816be0 */
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    fVar6 = *(float *)(lVar3 + 0x188);
    fVar7 = *(float *)(((unsigned char *)self) + 0x6c);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    cocos2d_Size_Size((Size *)aSStack_78,fVar5 * fVar6,fVar7 * *(float *)(lVar3 + 0x188));
    cocos2d_SpriteFrame_createWithTexture(pTVar4,(Rect *)aRStack_68,SVar1 != (unsigned char)0x0,(Vec2 *)&local_70,(Size *)aSStack_78);
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_getSpriteFrame(0x716ab4UL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_getSpriteFrame));
