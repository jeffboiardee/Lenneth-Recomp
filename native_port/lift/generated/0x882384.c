#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getContentSize @ 0x882384

/* cocos2d_Texture2D_getContentSize() const */

void cocos2d_Texture2D_getContentSize(void)

{
  long in_x0;
  long lVar1;
  Size *in_x8;
  float fVar2;
  
  cocos2d_Size_Size(in_x8);
  fVar2 = *(float *)(in_x0 + 0x24);
  lVar1 = (decltype(lVar1))cocos2d_Director_getInstance();
  *(float *)in_x8 = fVar2 / *(float *)(lVar1 + 0x188);
  fVar2 = *(float *)(in_x0 + 0x28);
  lVar1 = (decltype(lVar1))cocos2d_Director_getInstance();
  *(float *)(((unsigned char *)in_x8) + 4) = fVar2 / *(float *)(lVar1 + 0x188);
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getContentSize(0x782384UL, (void *)static_cast<void (*)()>(&cocos2d_Texture2D_getContentSize));
