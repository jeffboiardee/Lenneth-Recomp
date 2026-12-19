#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releaseGLTexture @ 0x882320

/* cocos2d_Texture2D_releaseGLTexture() */

void __thiscall cocos2d_Texture2D_releaseGLTexture(Texture2D *self)

{
  if (*(uint *)(((unsigned char *)self) + 0x18) != 0) {
    cocos2d_GL_deleteTexture(*(uint *)(((unsigned char *)self) + 0x18));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x18) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_releaseGLTexture(0x782320UL, (void *)static_cast<void (*)(Texture2D *)>(&cocos2d_Texture2D_releaseGLTexture));
