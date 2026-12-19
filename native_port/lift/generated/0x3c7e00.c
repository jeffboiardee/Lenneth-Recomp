#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUniformLocation @ 0x3c7e00

void __thiscall lift_c_cocos2d_GLProgram_getUniformLocation(GLProgram *self,void *param_1) LIFT_C_LABEL("cocos2d_GLProgram_getUniformLocation");
void __thiscall lift_c_cocos2d_GLProgram_getUniformLocation(GLProgram *self,void *param_1)

{
  lift_icall((void *)&PTR_getUniformLocation_00bb7790, self, param_1);
  return;
}


