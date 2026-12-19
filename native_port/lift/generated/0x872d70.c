#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOrCreateWithGLProgram @ 0x872d70

/* cocos2d_GLProgramState_getOrCreateWithGLProgram(cocos2d::GLProgram*) */

/* NOTE: hand-fixed: returns GLProgramStateCache::getGLProgramState(program) (tail call; Ghidra dropped the result). */
GLProgramState * cocos2d_GLProgramState_getOrCreateWithGLProgram(GLProgram *param_1)

{
  GLProgramStateCache *self;
  
  self = (GLProgramStateCache *)cocos2d_GLProgramStateCache_getInstance();
  return (GLProgramState *)cocos2d_GLProgramStateCache_getGLProgramState(self,param_1);
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_getOrCreateWithGLProgram(0x772d70UL, (void *)static_cast<GLProgramState * (*)(GLProgram *)>(&cocos2d_GLProgramState_getOrCreateWithGLProgram));
