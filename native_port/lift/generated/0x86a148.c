#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createWithByteArrays @ 0x86a148

/* cocos2d_GLProgram_createWithByteArrays(char const*, char const*) */

void cocos2d_GLProgram_createWithByteArrays(char *param_1,char *param_2)

{
  createWithByteArrays(param_1,param_2,(void *)&DAT_00d89e88);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_createWithByteArrays(0x76a148UL, (void *)static_cast<void (*)(char *, char *)>(&cocos2d_GLProgram_createWithByteArrays));
