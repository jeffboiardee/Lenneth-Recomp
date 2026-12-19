#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgramState @ 0x7ff61c

/* cocos2d_Node_getGLProgramState() const */

undefined8 __thiscall cocos2d_Node_getGLProgramState(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1c0);
}


static lift_fn_register lift_reg_cocos2d_Node_getGLProgramState(0x6ff61cUL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getGLProgramState));
