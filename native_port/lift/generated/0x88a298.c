#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// findVolotileTexture @ 0x88a298

/* cocos2d_VolatileTextureMgr_findVolotileTexture(cocos2d::Texture2D*) */

VolatileTexture * cocos2d_VolatileTextureMgr_findVolotileTexture(Texture2D *param_1)

{
  undefined *puVar1;
  long *plVar2;
  undefined *puVar3;
  long lVar4;
  VolatileTexture *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__textures_00bc0618, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR__textures_00bc0618, 0, 8);
  do {
    puVar3 = (undefined *)(*(undefined **)(puVar3 + 8));
    if (puVar3 == (decltype(puVar3))lift_load(&PTR__textures_00bc0618, 0, 8)) goto LAB_0088a2dc;
    self = (VolatileTexture *)(*(VolatileTexture **)(puVar3 + 0x10));
  } while (*(Texture2D **)self != param_1);
  if (self == (VolatileTexture *)0x0) {
LAB_0088a2dc:
    self = (VolatileTexture *)(lift_new(0xd0));
    if (self != (VolatileTexture *)0x0) {
                    /* try { // try from 0088a2f4 to 0088a2ff has its CatchHandler @ 0088a33c */
      cocos2d_VolatileTexture_VolatileTexture(self,param_1);
    }
    plVar2 = (long *)(lift_new(0x18));
    lVar4 = *(long *)puVar1;
    plVar2[1] = (long)puVar1;
    plVar2[2] = (long)self;
    *plVar2 = lVar4;
    *(long **)(lVar4 + 8) = plVar2;
    *(long **)puVar1 = plVar2;
    *(long *)(puVar1 + 0x10) = *(long *)(puVar1 + 0x10) + 1;
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_VolatileTextureMgr_findVolotileTexture(0x78a298UL, (void *)static_cast<VolatileTexture * (*)(Texture2D *)>(&cocos2d_VolatileTextureMgr_findVolotileTexture));
