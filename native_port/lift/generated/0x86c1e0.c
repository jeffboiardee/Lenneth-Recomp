#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith2fv @ 0x86c1e0

/* cocos2d_GLProgram_setUniformLocationWith2fv(int, float const*, unsigned int) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith2fv__0x86c1e0(GLProgram *self,int param_1,float *param_2,uint param_3)

{
  ulong uVar1;
  
  uVar1 = (decltype(uVar1))cocos2d_GLProgram_updateUniformLocation(self,param_1,param_2,param_3 << 3);
  if ((uVar1 & 1) == 0) {
    return;
  }
  glUniform2fv(param_1,param_3,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith2fv__0x86c1e0(0x76c1e0UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith2fv__0x86c1e0));
