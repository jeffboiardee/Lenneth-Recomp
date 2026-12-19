#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithFile @ 0x814bdc

/* cocos2d_Sprite_initWithFile(lift_string const&, cocos2d::Rect const&) */

undefined8 __thiscall
cocos2d_Sprite_initWithFile(Sprite *self,void *param_1,Rect *param_2)

{
  ulong uVar1;
  alignas(8) unsigned char bVar2[0x18];
  TextureCache *this_00;
  long lVar3;
  undefined8 uVar4;
  void *pbVar5;
  
  lift_store(&bVar2, (uint64_t)(*(uint64_t *)param_1));
  uVar1 = (ulong)((byte)lift_load(&bVar2, 0, 1) >> 1);
  if (((byte)lift_load(&bVar2, 0, 1) & 1) != 0) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
  }
  if (uVar1 != 0) {
    if ((lift_string *)
        (((unsigned char *)self) + 0x4b8) !=
        (lift_string *)param_1) {
      pbVar5 = (void *)(*(void **)((char *)param_1 + 0x10));
      if (((byte)lift_load(&bVar2, 0, 1) & 1) == 0) {
        pbVar5 = (void *)((char *)param_1 + 1);
      }
      lift_string_assign((lift_string *)
             (((unsigned char *)self) + 0x4b8),(char *)pbVar5,uVar1);
    }
    *(undefined4 *)(((unsigned char *)self) + 0x4d0) = 0;
    this_00 = (TextureCache *)cocos2d_Director_getTextureCache(*(Director **)(((unsigned char *)self) + 0x180));
    lVar3 = (decltype(lVar3))cocos2d_TextureCache_addImage(this_00,param_1);
    if (lVar3 != 0) {
                    /* WARNING: Could not recover jumptable at 0x00814c64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar4 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5c8), self,lVar3,param_2);
      return uVar4;
    }
  }
  return 0;
}


static lift_fn_register lift_reg_cocos2d_Sprite_initWithFile(0x714bdcUL, (void *)static_cast<undefined8 (*)(Sprite *, void *, Rect *)>(&cocos2d_Sprite_initWithFile));
