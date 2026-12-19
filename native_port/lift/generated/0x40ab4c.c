#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexture @ 0x40ab4c

/* ss_CustomSprite_setTexture(cocos2d::Texture2D*) */

void __thiscall ss_CustomSprite_setTexture(CustomSprite *self,Texture2D *param_1)

{
  long lVar1;
  undefined8 uVar2;
  TextureCache *pTVar3;
  Image *this_00;
  Ref *this_01;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x1c0) == 0) {
    lift_string_lift_string
              (((lift_string *)frame_50),*(char **)lift_load(&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP_00bc1d38, 0, 8));
                    /* try { // try from 0040ab90 to 0040abaf has its CatchHandler @ 0040ad20 */
    uVar2 = (decltype(uVar2))cocos2d_GLProgramState_getOrCreateWithGLProgramName((void *)((lift_string *)frame_50),param_1);
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x300), self,uVar2);
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
  }
  if (param_1 == (Texture2D *)0x0) {
    pTVar3 = (TextureCache *)cocos2d_Director_getTextureCache(*(Director **)(((unsigned char *)self) + 0x180));
    lift_string_lift_string(((lift_string *)frame_50),"/cc_2x2_white_image");
                    /* try { // try from 0040abe0 to 0040abeb has its CatchHandler @ 0040ad1c */
    param_1 = (Texture2D *)cocos2d_TextureCache_getTextureForKey(pTVar3,(void *)((lift_string *)frame_50));
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    if (param_1 == (Texture2D *)0x0) {
      this_00 = (Image *)(lift_new(0x158));
      if (this_00 != (Image *)0x0) {
                    /* try { // try from 0040ac1c to 0040ac23 has its CatchHandler @ 0040acfc */
        cocos2d_Image_Image(this_00);
      }
      cocos2d_Image_initWithRawData(this_00,&DAT_00bc6074,0x10,2,2,8,false);
      pTVar3 = (TextureCache *)cocos2d_Director_getTextureCache(*(Director **)(((unsigned char *)self) + 0x180));
      lift_string_lift_string(((lift_string *)frame_50),"/cc_2x2_white_image");
                    /* try { // try from 0040ac64 to 0040ac73 has its CatchHandler @ 0040ad18 */
      param_1 = (Texture2D *)
                cocos2d_TextureCache_addImage(pTVar3,this_00,(void *)((lift_string *)frame_50));
      if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_50 + 0x10))));
      }
      if (this_00 != (Image *)0x0) {
        cocos2d_Ref_release((Ref *)this_00);
      }
    }
  }
  if ((*(long *)(((unsigned char *)self) + 0x2d8) == 0) &&
     (this_01 = *(Ref **)(((unsigned char *)self) + 0x330), this_01 != (Ref *)param_1)) {
    if (param_1 != (Texture2D *)0x0) {
      cocos2d_Ref_retain((Ref *)param_1);
      this_01 = (Ref *)(*(Ref **)(((unsigned char *)self) + 0x330));
    }
    if (this_01 != (Ref *)0x0) {
      cocos2d_Ref_release(this_01);
    }
    *(Texture2D **)(((unsigned char *)self) + 0x330) = param_1;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x600), self);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_setTexture(0x30ab4cUL, (void *)static_cast<void (*)(CustomSprite *, Texture2D *)>(&ss_CustomSprite_setTexture));
