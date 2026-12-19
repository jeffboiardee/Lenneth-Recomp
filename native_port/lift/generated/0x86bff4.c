#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith2f @ 0x86bff4

/* cocos2d_GLProgram_setUniformLocationWith2f(int, float, float) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith2f__0x86bff4(GLProgram *self,int param_1,float param_2,float param_3)

{
  long lVar1;
  ulong uVar2;
  undefined4 in_register_00005004;
  undefined4 in_register_00005024;
  float local_40;
  float fStack_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  local_40 = param_2;
  fStack_3c = param_3;
  uVar2 = (decltype(uVar2))cocos2d_GLProgram_updateUniformLocation(self,param_1,&local_40,8);
  if ((uVar2 & 1) != 0) {
    glUniform2f(CONCAT44(in_register_00005004,param_2),CONCAT44(in_register_00005024,param_3),
                param_1);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith2f(0x76bff4UL, (void *)static_cast<void (*)(GLProgram *, int, float, float)>(&cocos2d_GLProgram_setUniformLocationWith2f__0x86bff4));
