#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// apply @ 0x873a44

/* cocos2d_GLProgramState_apply(cocos2d::Mat4 const&) */

void __thiscall cocos2d_GLProgramState_apply__0x873a44(GLProgramState *self,Mat4 *param_1)

{
  long *plVar1;
  
  cocos2d_GLProgramState_updateUniformsAndAttributes(self);
  cocos2d_GLProgram_use(*(GLProgram **)(((unsigned char *)self) + 0xb8));
  cocos2d_GLProgram_setUniformsForBuiltins(*(GLProgram **)(((unsigned char *)self) + 0xb8),param_1);
  cocos2d_GLProgramState_applyAttributes(self,true);
  cocos2d_GLProgramState_updateUniformsAndAttributes(self);
  for (plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x48)); plVar1 != (long *)0x0; plVar1 = (long *)*plVar1) {
    cocos2d_UniformValue_apply((UniformValue *)(plVar1 + 3));
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_apply(0x773a44UL, (void *)static_cast<void (*)(GLProgramState *, Mat4 *)>(&cocos2d_GLProgramState_apply__0x873a44));
