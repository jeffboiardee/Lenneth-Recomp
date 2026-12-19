#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x8d8590

/* cocos2d_VertexAttribBinding_bind() */

void __thiscall cocos2d_VertexAttribBinding_bind__0x8d8590(VertexAttribBinding *self)

{
  undefined4 uVar1;
  long *plVar2;
  
  if (*(uint *)(((unsigned char *)self) + 0xc) != 0) {
    cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0xc));
    return;
  }
  uVar1 = (decltype(uVar1))cocos2d_VertexBuffer_getVBO(*(VertexBuffer **)(*(long *)(*(long *)(((unsigned char *)self) + 0x10) + 0x18) + 0x18));
  glBindBuffer(0x8892,uVar1);
  uVar1 = (decltype(uVar1))cocos2d_IndexBuffer_getVBO(*(IndexBuffer **)(*(long *)(((unsigned char *)self) + 0x10) + 0x10));
  glBindBuffer(0x8893,uVar1);
  cocos2d_GL_enableVertexAttribs(*(uint *)(((unsigned char *)self) + 0x48));
  for (plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x30)); plVar2 != (long *)0x0; plVar2 = (long *)*plVar2) {
    cocos2d_VertexAttribValue_apply((VertexAttribValue *)(plVar2 + 5));
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_VertexAttribBinding_bind(0x7d8590UL, (void *)static_cast<void (*)(VertexAttribBinding *)>(&cocos2d_VertexAttribBinding_bind__0x8d8590));
