#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBO @ 0x886db8

/* cocos2d_TextureAtlas_setupVBO() */

void __thiscall cocos2d_TextureAtlas_setupVBO(TextureAtlas *self)

{
  glGenBuffers(2,((unsigned char *)self) + 0x1c);
  cocos2d_GL_bindVAO(0);
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1c));
  glBufferData(0x8892,*(long *)(((unsigned char *)self) + 0x30) * 0x60,*(undefined8 *)(((unsigned char *)self) + 0x40),0x88e8);
  glBindBuffer(0x8892,0);
  glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x20));
  glBufferData(0x8893,*(long *)(((unsigned char *)self) + 0x30) * 0xc,*(undefined8 *)(((unsigned char *)self) + 0x10),0x88e4);
  glBindBuffer(0x8893,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_setupVBO(0x786db8UL, (void *)static_cast<void (*)(TextureAtlas *)>(&cocos2d_TextureAtlas_setupVBO));
