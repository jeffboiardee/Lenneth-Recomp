#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVertexAttribsFlags @ 0x873d30

/* cocos2d_GLProgramState_getVertexAttribsFlags() const */

undefined4 __thiscall cocos2d_GLProgramState_getVertexAttribsFlags(GLProgramState *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0xb4);
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_getVertexAttribsFlags(0x773d30UL, (void *)static_cast<undefined4 (*)(GLProgramState *)>(&cocos2d_GLProgramState_getVertexAttribsFlags));
