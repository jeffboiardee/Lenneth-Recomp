#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith4fv @ 0x86c28c

/* cocos2d_GLProgram_setUniformLocationWith4fv(int, float const*, unsigned int) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith4fv__0x86c28c(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  ulong uVar1;
  
  uVar1 = (decltype(uVar1))cocos2d_GLProgram_updateUniformLocation(self,param_1,param_2,param_3 << 4);
  if ((uVar1 & 1) == 0) {
    return;
  }
  glUniform4fv(param_1,param_3,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith4fv__0x86c28c(0x76c28cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith4fv__0x86c28c));
