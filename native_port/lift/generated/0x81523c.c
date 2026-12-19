#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexture @ 0x81523c

/* cocos2d_Sprite_setTexture(lift_string const&) */

void __thiscall cocos2d_Sprite_setTexture(Sprite *self,void *param_1)

{
  long lVar1;
  Director *this_00;
  TextureCache *this_01;
  Texture2D *this_02;
  alignas(8) unsigned char aSStack_50[0x8];
  alignas(8) unsigned char aRStack_48[0x8];
  alignas(8) unsigned char aSStack_40[0x8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  this_00 = (Director *)cocos2d_Director_getInstance();
  this_01 = (TextureCache *)cocos2d_Director_getTextureCache(this_00);
  this_02 = (Texture2D *)cocos2d_TextureCache_addImage(this_01,param_1);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x530), self,this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x3fc) = *(undefined8 *)lift_load(&PTR_ZERO_00bc1870, 0, 8);
  cocos2d_Rect_Rect((Rect *)aRStack_48,(Rect *)lift_load(&PTR_ZERO_00bbff08, 0, 8));
  if (this_02 != (Texture2D *)0x0) {
                    /* try { // try from 008152b4 to 008152cf has its CatchHandler @ 00815310 */
    cocos2d_Texture2D_getContentSize(this_02);
    lift_assign_blob((Size *)aSStack_40,(Size *)aSStack_50);
  }
                    /* try { // try from 008152d8 to 008152e3 has its CatchHandler @ 0081530c */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x540), self,(Rect *)aRStack_48);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setTexture(0x71523cUL, (void *)static_cast<void (*)(Sprite *, void *)>(&cocos2d_Sprite_setTexture));
