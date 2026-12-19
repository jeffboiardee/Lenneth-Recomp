#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSpriteFrame @ 0x8168a4

/* cocos2d_Sprite_setSpriteFrame(cocos2d::SpriteFrame*) */

void __thiscall cocos2d_Sprite_setSpriteFrame__0x8168a4(Sprite *self,SpriteFrame *param_1)

{
  unsigned char SVar1;
  Ref *this_00;
  undefined8 *puVar2;
  long lVar3;
  ulong uVar4;
  PolygonInfo *pPVar5;
  undefined8 uVar6;
  
  this_00 = (Ref *)(*(Ref **)(((unsigned char *)self) + 0x338));
  if (this_00 != (Ref *)param_1) {
    if (this_00 != (Ref *)0x0) {
      cocos2d_Ref_release(this_00);
    }
    *(SpriteFrame **)(((unsigned char *)self) + 0x338) = param_1;
    cocos2d_Ref_retain((Ref *)param_1);
  }
  puVar2 = (undefined8 *)cocos2d_SpriteFrame_getOffset(param_1);
  *(undefined8 *)(((unsigned char *)self) + 0x3fc) = *puVar2;
  lVar3 = (decltype(lVar3))cocos2d_SpriteFrame_getTexture(param_1);
  if (lVar3 != *(long *)(((unsigned char *)self) + 0x330)) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x530), self,lVar3);
  }
  SVar1 = *(unsigned char *)(((unsigned char *)param_1) + 0x40);
  ((unsigned char *)self)[1000] = SVar1;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x548), self,((unsigned char *)param_1) + 0x44,SVar1,((unsigned char *)param_1) + 0x28);
  uVar4 = (decltype(uVar4))cocos2d_SpriteFrame_hasPolygonInfo(param_1);
  if ((uVar4 & 1) != 0) {
    pPVar5 = (PolygonInfo *)cocos2d_SpriteFrame_getPolygonInfo(param_1);
    cocos2d_PolygonInfo_assign((PolygonInfo *)(((unsigned char *)self) + 0x468),pPVar5);
  }
  uVar4 = (decltype(uVar4))cocos2d_SpriteFrame_hasAnchorPoint(param_1);
  if ((uVar4 & 1) == 0) {
    return;
  }
  uVar6 = (decltype(uVar6))cocos2d_SpriteFrame_getAnchorPoint(param_1);
                    /* WARNING: Could not recover jumptable at 0x00816980. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x138), self,uVar6);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setSpriteFrame__0x8168a4(0x7168a4UL, reinterpret_cast<void *>(&cocos2d_Sprite_setSpriteFrame__0x8168a4));
