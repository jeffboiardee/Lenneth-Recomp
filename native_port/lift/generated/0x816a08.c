#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isFrameDisplayed @ 0x816a08

/* cocos2d_Sprite_isFrameDisplayed(cocos2d::SpriteFrame*) const */

uint __thiscall cocos2d_Sprite_isFrameDisplayed(Sprite *self,SpriteFrame *param_1)

{
  long lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  Texture2D *this_00;
  Vec2 *this_01;
  alignas(8) unsigned char aRStack_48[0x10];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Rect_Rect((Rect *)aRStack_48,(Rect *)(((unsigned char *)param_1) + 0x44));
                    /* try { // try from 00816a40 to 00816a7b has its CatchHandler @ 00816ab0 */
  uVar5 = (decltype(uVar5))cocos2d_Rect_equals((Rect *)aRStack_48,(Rect *)(((unsigned char *)self) + 0x3d8));
  if ((uVar5 & 1) != 0) {
    this_00 = (Texture2D *)cocos2d_SpriteFrame_getTexture(param_1);
    iVar2 = cocos2d_Texture2D_getName(this_00);
    iVar3 = cocos2d_Texture2D_getName(*(Texture2D **)(((unsigned char *)self) + 0x330));
    if (iVar2 == iVar3) {
      this_01 = (Vec2 *)cocos2d_SpriteFrame_getOffset(param_1);
      uVar4 = (decltype(uVar4))cocos2d_Vec2_equals(this_01,((unsigned char *)self) + 0x3fc);
      goto LAB_00816a84;
    }
  }
  uVar4 = 0;
LAB_00816a84:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4 & 1;
}


static lift_fn_register lift_reg_cocos2d_Sprite_isFrameDisplayed(0x716a08UL, (void *)static_cast<uint (*)(Sprite *, SpriteFrame *)>(&cocos2d_Sprite_isFrameDisplayed));
