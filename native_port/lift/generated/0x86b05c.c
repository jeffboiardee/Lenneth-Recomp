#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithByteArrays @ 0x86b05c

/* cocos2d_GLProgram_initWithByteArrays(char const*, char const*) */

void __thiscall cocos2d_GLProgram_initWithByteArrays__0x86b05c(GLProgram *self,char *param_1,char *param_2)

{
  cocos2d_GLProgram_initWithByteArrays(self,param_1,param_2,(void *)&DAT_00d89e88);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_initWithByteArrays(0x76b05cUL, (void *)static_cast<void (*)(GLProgram *, char *, char *)>(&cocos2d_GLProgram_initWithByteArrays__0x86b05c));
