#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithPolygon @ 0x814d74

/* cocos2d_Sprite_initWithPolygon(cocos2d::PolygonInfo const&) */

unsigned long __thiscall cocos2d_Sprite_initWithPolygon(Sprite *self,PolygonInfo *param_1)

{
  long lVar1;
  TextureCache *this_00;
  long lVar2;
  ulong uVar3;
  undefined8 uVar4;
  undefined1 auStack_40 [8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  this_00 = (TextureCache *)cocos2d_Director_getTextureCache(*(Director **)(((unsigned char *)self) + 0x180));
  lVar2 = (decltype(lVar2))cocos2d_TextureCache_addImage(this_00,(void *)(((unsigned char *)param_1) + 0x10));
  uVar4 = 0;
  if (lVar2 != 0) {
    uVar3 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5b8), self,lVar2);
    if ((uVar3 & 1) == 0) {
      uVar4 = 0;
    }
    else {
      cocos2d_PolygonInfo_assign((PolygonInfo *)(((unsigned char *)self) + 0x468),param_1);
      Size::operator/((Size *)(((unsigned char *)self) + 0x470),*(float *)(*(long *)(((unsigned char *)self) + 0x180) + 0x188));
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x150), self,auStack_40);
      uVar4 = 1;
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4;
}


static lift_fn_register lift_reg_cocos2d_Sprite_initWithPolygon(0x714d74UL, (void *)static_cast<unsigned long (*)(Sprite *, PolygonInfo *)>(&cocos2d_Sprite_initWithPolygon));
