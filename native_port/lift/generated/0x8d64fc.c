#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// preBatchDraw @ 0x8d64fc

/* cocos2d_MeshCommand_preBatchDraw() */

void __thiscall cocos2d_MeshCommand_preBatchDraw__0x8d64fc(MeshCommand *self)

{
  uint uVar1;
  ulong uVar2;
  GLProgramState *this_00;
  
  if (*(long *)(((unsigned char *)self) + 0x98) != 0) {
    return;
  }
  cocos2d_Configuration_getInstance();
  uVar2 = (decltype(uVar2))cocos2d_Configuration_supportsShareableVAO();
  if (((uVar2 & 1) == 0) || (*(int *)(((unsigned char *)self) + 0x38) != 0)) {
    uVar1 = *(uint *)(((unsigned char *)self) + 0x38);
  }
  else {
    cocos2d_MeshCommand_buildVAO(self);
    uVar1 = *(uint *)(((unsigned char *)self) + 0x38);
  }
  if (uVar1 != 0) {
    cocos2d_GL_bindVAO(uVar1);
    return;
  }
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x3c));
  if (*(long *)(((unsigned char *)self) + 0x98) == 0) {
    this_00 = (GLProgramState *)(*(GLProgramState **)(((unsigned char *)self) + 0xa0));
  }
  else {
    this_00 = (GLProgramState *)
              cocos2d_Pass_getGLProgramState((Pass *)**(undefined8 **)(*(long *)(*(long *)(((unsigned char *)self) + 0x98) + 0x78) + 0x60))
    ;
  }
  cocos2d_GLProgramState_applyAttributes(this_00,true);
  glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x40));
  return;
}


static lift_fn_register lift_reg_cocos2d_MeshCommand_preBatchDraw(0x7d64fcUL, (void *)static_cast<void (*)(MeshCommand *)>(&cocos2d_MeshCommand_preBatchDraw__0x8d64fc));
