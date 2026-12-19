#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgram @ 0x7ff6dc

/* cocos2d_Node_getGLProgram() const */

undefined8 __thiscall cocos2d_Node_getGLProgram(Node *self)

{
  if (*(long *)(((unsigned char *)self) + 0x1c0) == 0) {
    return 0;
  }
  return *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x1c0) + 0xb8);
}


static lift_fn_register lift_reg_cocos2d_Node_getGLProgram(0x6ff6dcUL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getGLProgram));
