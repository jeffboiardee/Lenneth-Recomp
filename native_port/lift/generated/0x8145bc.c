#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createWithTexture @ 0x8145bc

/* cocos2d_Sprite_createWithTexture__0x8145bc(cocos2d::Texture2D*, cocos2d::Rect const&, bool) */

Sprite * cocos2d_Sprite_createWithTexture__0x8145bc(Texture2D *param_1,Rect *param_2,bool param_3)

{
  Sprite *self;
  ulong uVar1;
  
  self = (Sprite *)(lift_new(0x4e0));
  if (self != (Sprite *)0x0) {
                    /* try { // try from 008145f0 to 008145f7 has its CatchHandler @ 0081464c */
    cocos2d_Sprite_Sprite(self);
    uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5d0), self,param_1,param_2,param_3);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Sprite *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_Sprite_createWithTexture__0x8145bc(0x7145bcUL, (void *)static_cast<Sprite * (*)(Texture2D *, Rect *, bool)>(&cocos2d_Sprite_createWithTexture__0x8145bc));
