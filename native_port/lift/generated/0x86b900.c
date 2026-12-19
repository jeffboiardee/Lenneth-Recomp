#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// use @ 0x86b900

/* cocos2d_GLProgram_use() */

void __thiscall cocos2d_GLProgram_use(GLProgram *self)

{
  cocos2d_GL_useProgram(*(uint *)(((unsigned char *)self) + 0xc));
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_use(0x76b900UL, (void *)static_cast<void (*)(GLProgram *)>(&cocos2d_GLProgram_use));
