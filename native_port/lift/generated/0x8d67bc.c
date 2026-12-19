#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// postBatchDraw @ 0x8d67bc

/* cocos2d_MeshCommand_postBatchDraw() */

void __thiscall cocos2d_MeshCommand_postBatchDraw(MeshCommand *self)

{
  if (*(long *)(((unsigned char *)self) + 0x98) != 0) {
    return;
  }
  if (*(int *)(((unsigned char *)self) + 0x38) == 0) {
    glBindBuffer(0x8893,0);
    glBindBuffer(0x8892,0);
  }
  else {
    cocos2d_GL_bindVAO(0);
  }
  cocos2d_RenderState_StateBlock_restore(0);
  return;
}


static lift_fn_register lift_reg_cocos2d_MeshCommand_postBatchDraw(0x7d67bcUL, (void *)static_cast<void (*)(MeshCommand *)>(&cocos2d_MeshCommand_postBatchDraw));
