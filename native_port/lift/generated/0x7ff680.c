#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGLProgram @ 0x7ff680

/* cocos2d_Node_setGLProgram(cocos2d::GLProgram*) */

void __thiscall cocos2d_Node_setGLProgram(Node *self,GLProgram *param_1)

{
  Ref *pRVar1;
  
  pRVar1 = (Ref *)(*(Ref **)(((unsigned char *)self) + 0x1c0));
  if (pRVar1 != (Ref *)0x0) {
    if (*(GLProgram **)(((unsigned char *)pRVar1) + 0xb8) == param_1) {
      return;
    }
    cocos2d_Ref_release(pRVar1);
  }
  pRVar1 = (Ref *)cocos2d_GLProgramState_getOrCreateWithGLProgram(param_1);
  *(Ref **)(((unsigned char *)self) + 0x1c0) = pRVar1;
  cocos2d_Ref_retain(pRVar1);
  cocos2d_GLProgramState_setNodeBinding(*(GLProgramState **)(((unsigned char *)self) + 0x1c0),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setGLProgram(0x6ff680UL, (void *)static_cast<void (*)(Node *, GLProgram *)>(&cocos2d_Node_setGLProgram));
