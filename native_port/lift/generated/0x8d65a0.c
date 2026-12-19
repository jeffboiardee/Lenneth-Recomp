#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// buildVAO @ 0x8d65a0

/* cocos2d_MeshCommand_buildVAO() */

void __thiscall cocos2d_MeshCommand_buildVAO__0x8d65a0(MeshCommand *self)

{
  uint uVar1;
  uint uVar2;
  GLProgramState *this_00;
  MeshCommand *pMVar3;
  uint uVar4;
  
  if (*(long *)(((unsigned char *)self) + 0x98) == 0) {
    this_00 = (GLProgramState *)(*(GLProgramState **)(((unsigned char *)self) + 0xa0));
  }
  else {
    this_00 = (GLProgramState *)
              cocos2d_Pass_getGLProgramState((Pass *)**(undefined8 **)(*(long *)(*(long *)(((unsigned char *)self) + 0x98) + 0x78) + 0x60))
    ;
  }
  pMVar3 = (MeshCommand *)(((unsigned char *)self) + 0x38);
  if (*(int *)pMVar3 != 0) {
    lift_icall((void *)(PTR_glDeleteVertexArraysOESEXT_00bc3d50), 1,pMVar3);
    *(int *)pMVar3 = 0;
    cocos2d_GL_bindVAO(0);
  }
  lift_icall((void *)(PTR_glGenVertexArraysOESEXT_00bc3f78), 1,pMVar3);
  cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0x38));
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x3c));
  uVar2 = (decltype(uVar2))cocos2d_GLProgramState_getVertexAttribsFlags(this_00);
  if (uVar2 != 0) {
    uVar4 = 0;
    do {
      uVar1 = 1 << (ulong)(uVar4 & 0x1f);
      if ((uVar1 & uVar2) != 0) {
        glEnableVertexAttribArray(uVar4);
      }
      uVar2 = uVar2 & (uVar1 ^ 0xffffffff);
      uVar4 = uVar4 + 1;
    } while (uVar2 != 0);
  }
  cocos2d_GLProgramState_applyAttributes(this_00,false);
  glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x40));
  cocos2d_GL_bindVAO(0);
  glBindBuffer(0x8892,0);
  glBindBuffer(0x8893,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_MeshCommand_buildVAO(0x7d65a0UL, (void *)static_cast<void (*)(MeshCommand *)>(&cocos2d_MeshCommand_buildVAO__0x8d65a0));
