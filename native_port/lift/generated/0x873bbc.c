#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyUniforms @ 0x873bbc

/* cocos2d_GLProgramState_applyUniforms() */

void __thiscall cocos2d_GLProgramState_applyUniforms__0x873bbc(GLProgramState *self)

{
  long *plVar1;
  
  cocos2d_GLProgramState_updateUniformsAndAttributes(self);
  for (plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x48)); plVar1 != (long *)0x0; plVar1 = (long *)*plVar1) {
    cocos2d_UniformValue_apply((UniformValue *)(plVar1 + 3));
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_applyUniforms(0x773bbcUL, (void *)static_cast<void (*)(GLProgramState *)>(&cocos2d_GLProgramState_applyUniforms__0x873bbc));
