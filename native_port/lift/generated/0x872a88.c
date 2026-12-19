#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_GLProgramState_GLProgramState(GLProgramState *self);
// create @ 0x872a88

/* cocos2d_GLProgramState_create(cocos2d::GLProgram*) */

GLProgramState * cocos2d_GLProgramState_create(GLProgram *param_1)

{
  GLProgramState *self;
  
  self = (GLProgramState *)(lift_new(0xf8));
  if (self != (GLProgramState *)0x0) {
                    /* try { // try from 00872ab0 to 00872ab7 has its CatchHandler @ 00872adc */
    cocos2d_GLProgramState_GLProgramState((GLProgramState *)self);
    cocos2d_GLProgramState_init(self,param_1);
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_create(0x772a88UL, (void *)static_cast<GLProgramState * (*)(GLProgram *)>(&cocos2d_GLProgramState_create));
