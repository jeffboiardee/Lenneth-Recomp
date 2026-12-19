#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAlphaTextureName @ 0x88236c

/* cocos2d_Texture2D_getAlphaTextureName() const */

undefined4 __thiscall cocos2d_Texture2D_getAlphaTextureName(Texture2D *self)

{
  if (*(long *)(((unsigned char *)self) + 0x68) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x68) + 0x18);
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getAlphaTextureName(0x78236cUL, (void *)static_cast<undefined4 (*)(Texture2D *)>(&cocos2d_Texture2D_getAlphaTextureName));
