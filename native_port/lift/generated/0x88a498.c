#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setHasMipmaps @ 0x88a498

/* cocos2d_VolatileTextureMgr_setHasMipmaps(cocos2d::Texture2D*, bool) */

void cocos2d_VolatileTextureMgr_setHasMipmaps(Texture2D *param_1,bool param_2)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))cocos2d_VolatileTextureMgr_findVolotileTexture(param_1);
  *(bool *)(lVar1 + 0x48) = param_2;
  return;
}


static lift_fn_register lift_reg_cocos2d_VolatileTextureMgr_setHasMipmaps(0x78a498UL, (void *)static_cast<void (*)(Texture2D *, bool)>(&cocos2d_VolatileTextureMgr_setHasMipmaps));
