#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexParameters @ 0x885264

/* cocos2d_Texture2D_setTexParameters(cocos2d::Texture2D::_TexParams const&) */

void __thiscall cocos2d_Texture2D_setTexParameters__0x885264(Texture2D *self,_TexParams *param_1)

{
  cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x18));
  glTexParameteri(0xde1,0x2801,*(undefined4 *)param_1);
  glTexParameteri(0xde1,0x2800,*(undefined4 *)(((unsigned char *)param_1) + 4));
  glTexParameteri(0xde1,0x2802,*(undefined4 *)(((unsigned char *)param_1) + 8));
  glTexParameteri(0xde1,0x2803,*(undefined4 *)(((unsigned char *)param_1) + 0xc));
  cocos2d_VolatileTextureMgr_setTexParameters(self,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_setTexParameters(0x785264UL, (void *)static_cast<void (*)(Texture2D *, _TexParams *)>(&cocos2d_Texture2D_setTexParameters__0x885264));
