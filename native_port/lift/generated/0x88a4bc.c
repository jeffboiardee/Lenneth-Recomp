#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexParameters @ 0x88a4bc

/* cocos2d_VolatileTextureMgr_setTexParameters(cocos2d::Texture2D*, cocos2d::Texture2D::_TexParams
   const&) */

void cocos2d_VolatileTextureMgr_setTexParameters(Texture2D *param_1,_TexParams *param_2)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))cocos2d_VolatileTextureMgr_findVolotileTexture(param_1);
  if (*(int *)param_2 != 0) {
    *(int *)(lVar1 + 0x4c) = *(int *)param_2;
  }
  if (*(int *)(((unsigned char *)param_2) + 4) != 0) {
    *(int *)(lVar1 + 0x50) = *(int *)(((unsigned char *)param_2) + 4);
  }
  if (*(int *)(((unsigned char *)param_2) + 8) != 0) {
    *(int *)(lVar1 + 0x54) = *(int *)(((unsigned char *)param_2) + 8);
  }
  if (*(int *)(((unsigned char *)param_2) + 0xc) != 0) {
    *(int *)(lVar1 + 0x58) = *(int *)(((unsigned char *)param_2) + 0xc);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_VolatileTextureMgr_setTexParameters(0x78a4bcUL, (void *)static_cast<void (*)(Texture2D *, _TexParams *)>(&cocos2d_VolatileTextureMgr_setTexParameters));
