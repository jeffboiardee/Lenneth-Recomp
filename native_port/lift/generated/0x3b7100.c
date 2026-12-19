#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgram @ 0x3b7100

void __thiscall lift_c_cocos2d_GLProgramCache_getGLProgram(GLProgramCache *self,void *param_1) LIFT_C_LABEL("cocos2d_GLProgramCache_getGLProgram");
void __thiscall lift_c_cocos2d_GLProgramCache_getGLProgram(GLProgramCache *self,void *param_1)

{
  lift_icall((void *)&PTR_getGLProgram_00baf110, self, param_1);
  return;
}


