#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initBG @ 0x4ae204

/* WindowManager_PARTS_DATA_initBG(char const*, int, cocos2d::Node*) */

void __thiscall
WindowManager_PARTS_DATA_initBG(PARTS_DATA *self,char *param_1,int param_2,Node *param_3)

{
  long lVar1;
  Director *this_00;
  TextureCache *this_01;
  Texture2D *pTVar2;
  long *plVar3;
    alignas(8) unsigned char frame_60[0x18];
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  this_00 = (Director *)cocos2d_Director_getInstance();
  this_01 = (TextureCache *)cocos2d_Director_getTextureCache(this_00);
  lift_string_lift_string(((lift_string *)frame_60),param_1);
                    /* try { // try from 004ae250 to 004ae25b has its CatchHandler @ 004ae31c */
  pTVar2 = (Texture2D *)cocos2d_TextureCache_addImage(this_01,(void *)((lift_string *)frame_60));
  if (((byte)((unsigned char *)frame_60)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_60 + 0x10))));
  }
  cocos2d_Rect_Rect((Rect *)((lift_string *)frame_60),0.0,0.0,100.0,100.0);
                    /* try { // try from 004ae28c to 004ae29b has its CatchHandler @ 004ae310 */
  plVar3 = (long *)cocos2d_Sprite_createWithTexture(pTVar2,((lift_string *)frame_60),false);
  *(long **)self = plVar3;
  pTVar2 = (Texture2D *)lift_icall((void *)(*plVar3 + 0x538), (void *)plVar3);  // Sprite::getTexture() on the new sprite
  cocos2d_Texture2D_setTexParameters(pTVar2,(_TexParams *)&DAT_009e656c);
  lift_icall((void *)(*(long *)((unsigned char *)param_3) + 0x200), param_3,*(undefined8 *)self,param_2);
  lift_icall((void *)(**(long **)((unsigned char *)self) + 0x160), *(long **)self,0);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_initBG(0x3ae204UL, (void *)static_cast<void (*)(PARTS_DATA *, char *, int, Node *)>(&WindowManager_PARTS_DATA_initBG));
