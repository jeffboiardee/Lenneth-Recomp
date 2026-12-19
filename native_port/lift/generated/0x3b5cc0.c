#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOrCreateWithGLProgramName @ 0x3b5cc0

long cocos2d_GLProgramState_getOrCreateWithGLProgramName(void *param_1,Texture2D *param_2)

{
  return lift_icall((void *)&PTR_getOrCreateWithGLProgramName_00bae6f0, param_1, param_2);
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_getOrCreateWithGLProgramName(0x2b5cc0UL, (void *)static_cast<long (*)(void *, Texture2D *)>(&cocos2d_GLProgramState_getOrCreateWithGLProgramName));
