#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setProjectionMatrixDirty @ 0x88c844

/* cocos2d_GL_setProjectionMatrixDirty() */

void cocos2d_GL_setProjectionMatrixDirty(void)

{
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_setProjectionMatrixDirty(0x78c844UL, (void *)static_cast<void (*)()>(&cocos2d_GL_setProjectionMatrixDirty));
