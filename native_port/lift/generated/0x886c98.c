#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBOandVAO @ 0x886c98

/* cocos2d_TextureAtlas_setupVBOandVAO() */

void __thiscall cocos2d_TextureAtlas_setupVBOandVAO(TextureAtlas *self)

{
  lift_icall((void *)(PTR_glGenVertexArraysOESEXT_00bc3f78), 1,((unsigned char *)self) + 0x18);
  cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0x18));
  glGenBuffers(2,((unsigned char *)self) + 0x1c);
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1c));
  glBufferData(0x8892,*(long *)(((unsigned char *)self) + 0x30) * 0x60,*(undefined8 *)(((unsigned char *)self) + 0x40),0x88e8);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0,3,0x1406,0,0x18,0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1,4,0x1401,1,0x18,0xc);
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2,2,0x1406,0,0x18,0x10);
  glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x20));
  glBufferData(0x8893,*(long *)(((unsigned char *)self) + 0x30) * 0xc,*(undefined8 *)(((unsigned char *)self) + 0x10),0x88e4);
  cocos2d_GL_bindVAO(0);
  glBindBuffer(0x8893,0);
  glBindBuffer(0x8892,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_setupVBOandVAO(0x786c98UL, (void *)static_cast<void (*)(TextureAtlas *)>(&cocos2d_TextureAtlas_setupVBOandVAO));
