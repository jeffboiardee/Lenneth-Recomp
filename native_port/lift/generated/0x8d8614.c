#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unbind @ 0x8d8614

/* cocos2d_VertexAttribBinding_unbind() */

void __thiscall cocos2d_VertexAttribBinding_unbind(VertexAttribBinding *self)

{
  if (*(int *)(((unsigned char *)self) + 0xc) == 0) {
    glBindBuffer(0x8892,0);
    glBindBuffer(0x8893,0);
    return;
  }
  cocos2d_GL_bindVAO(0);
  return;
}


static lift_fn_register lift_reg_cocos2d_VertexAttribBinding_unbind(0x7d8614UL, (void *)static_cast<void (*)(VertexAttribBinding *)>(&cocos2d_VertexAttribBinding_unbind));
