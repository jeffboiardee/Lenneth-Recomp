#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBOAndVAO @ 0x87d740

/* cocos2d_Renderer_setupVBOAndVAO() */

void __thiscall cocos2d_Renderer_setupVBOAndVAO(Renderer *self)

{
  lift_icall((void *)(PTR_glGenVertexArraysOESEXT_00bc3f78), 1,((unsigned char *)self) + 0x1b0078);
  cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0x1b0078));
  glGenBuffers(2,((unsigned char *)self) + 0x1b007c);
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1b007c));
  glBufferData(0x8892,0x180000,((unsigned char *)self) + 0x78,0x88e8);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0,3,0x1406,0,0x18,0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1,4,0x1401,1,0x18,0xc);
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2,2,0x1406,0,0x18,0x10);
  glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x1b0080));
  glBufferData(0x8893,0x30000,((unsigned char *)self) + 0x180078,0x88e4);
  cocos2d_GL_bindVAO(0);
  glBindBuffer(0x8893,0);
  glBindBuffer(0x8892,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_setupVBOAndVAO(0x77d740UL, (void *)static_cast<void (*)(Renderer *)>(&cocos2d_Renderer_setupVBOAndVAO));
