#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyGLProgram @ 0x873aa8

/* cocos2d_GLProgramState_applyGLProgram(cocos2d::Mat4 const&) */

void __thiscall cocos2d_GLProgramState_applyGLProgram(GLProgramState *self,Mat4 *param_1)

{
  cocos2d_GLProgramState_updateUniformsAndAttributes(self);
  cocos2d_GLProgram_use(*(GLProgram **)(((unsigned char *)self) + 0xb8));
  cocos2d_GLProgram_setUniformsForBuiltins(*(GLProgram **)(((unsigned char *)self) + 0xb8),param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_applyGLProgram(0x773aa8UL, (void *)static_cast<void (*)(GLProgramState *, Mat4 *)>(&cocos2d_GLProgramState_applyGLProgram));
