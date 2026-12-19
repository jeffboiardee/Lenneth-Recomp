#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// listenRendererRecreated @ 0x886bc8

/* cocos2d_TextureAtlas_listenRendererRecreated(cocos2d::EventCustom*) */

void cocos2d_TextureAtlas_listenRendererRecreated(EventCustom *param_1)

{
  ulong uVar1;
  
  cocos2d_Configuration_getInstance();
  uVar1 = (decltype(uVar1))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar1 & 1) == 0) {
    cocos2d_TextureAtlas_setupVBO((TextureAtlas *)param_1);
  }
  else {
    cocos2d_TextureAtlas_setupVBOandVAO((TextureAtlas *)param_1);
  }
  ((unsigned char *)param_1)[0x24] = (unsigned char)0x1;
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_listenRendererRecreated(0x786bc8UL, (void *)static_cast<void (*)(EventCustom *)>(&cocos2d_TextureAtlas_listenRendererRecreated));
