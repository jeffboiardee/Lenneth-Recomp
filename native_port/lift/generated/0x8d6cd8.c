#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgramState @ 0x8d6cd8

/* cocos2d_Pass_getGLProgramState() const */

undefined8 __thiscall cocos2d_Pass_getGLProgramState(Pass *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x48);
}


static lift_fn_register lift_reg_cocos2d_Pass_getGLProgramState(0x7d6cd8UL, (void *)static_cast<undefined8 (*)(Pass *)>(&cocos2d_Pass_getGLProgramState));
