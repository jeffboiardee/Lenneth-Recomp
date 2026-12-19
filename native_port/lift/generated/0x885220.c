#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// generateMipmap @ 0x885220

/* cocos2d_Texture2D_generateMipmap() */

void __thiscall cocos2d_Texture2D_generateMipmap(Texture2D *self)

{
  cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x18));
  glGenerateMipmap(0xde1);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2d) = 0x1;
  cocos2d_VolatileTextureMgr_setHasMipmaps(self,true);
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_generateMipmap(0x785220UL, (void *)static_cast<void (*)(Texture2D *)>(&cocos2d_Texture2D_generateMipmap));
