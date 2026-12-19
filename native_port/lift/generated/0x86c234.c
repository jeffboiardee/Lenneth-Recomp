#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith3fv @ 0x86c234

/* cocos2d_GLProgram_setUniformLocationWith3fv(int, float const*, unsigned int) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith3fv__0x86c234(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  ulong uVar1;
  
  uVar1 = (decltype(uVar1))cocos2d_GLProgram_updateUniformLocation(self,param_1,param_2,param_3 * 0xc);
  if ((uVar1 & 1) == 0) {
    return;
  }
  glUniform3fv(param_1,param_3,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith3fv__0x86c234(0x76c234UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith3fv__0x86c234));
