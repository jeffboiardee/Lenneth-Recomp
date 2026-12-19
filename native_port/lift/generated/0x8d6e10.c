#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x8d6e10

/* cocos2d_Pass_bind(cocos2d::Mat4 const&, bool) */

void __thiscall cocos2d_Pass_bind(Pass *self,Mat4 *param_1,bool param_2)

{
  GLProgramState *this_00;
  
  if ((param_2) && (*(VertexAttribBinding **)(((unsigned char *)self) + 0x50) != (VertexAttribBinding *)0x0)) {
    cocos2d_VertexAttribBinding_bind(*(VertexAttribBinding **)(((unsigned char *)self) + 0x50));
  }
  this_00 = (GLProgramState *)(*(GLProgramState **)(((unsigned char *)self) + 0x48));
  if (this_00 == (GLProgramState *)0x0) {
    this_00 = (GLProgramState *)
              cocos2d_Node_getGLProgramState(*(Node **)(*(long *)(*(long *)(((unsigned char *)self) + 0x20) + 0x20) + 0x80));
  }
  cocos2d_GLProgramState_applyGLProgram(this_00,param_1);
  cocos2d_GLProgramState_applyUniforms(this_00);
  cocos2d_RenderState_bind((RenderState *)self,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Pass_bind(0x7d6e10UL, (void *)static_cast<void (*)(Pass *, Mat4 *, bool)>(&cocos2d_Pass_bind));
