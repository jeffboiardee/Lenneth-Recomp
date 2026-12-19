#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// parseUniforms @ 0x3b81d0

void __thiscall cocos2d_GLProgram_parseUniforms__0x3b81d0(GLProgram *self)

{
  lift_icall((void *)&PTR_parseUniforms_00baf978, self);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_parseUniforms__0x3b81d0(0x2b81d0UL, reinterpret_cast<void *>(&cocos2d_GLProgram_parseUniforms__0x3b81d0));
