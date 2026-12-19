#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// parseVertexAttribs @ 0x3bd4a0

void __thiscall cocos2d_GLProgram_parseVertexAttribs__0x3bd4a0(GLProgram *self)

{
  lift_icall((void *)&PTR_parseVertexAttribs_00bb22e0, self);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_parseVertexAttribs__0x3bd4a0(0x2bd4a0UL, reinterpret_cast<void *>(&cocos2d_GLProgram_parseVertexAttribs__0x3bd4a0));
