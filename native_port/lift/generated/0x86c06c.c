#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith3f @ 0x86c06c

/* cocos2d_GLProgram_setUniformLocationWith3f(int, float, float, float) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith3f__0x86c06c(GLProgram *self,int param_1,float param_2,float param_3,float param_4)

{
  long lVar1;
  ulong uVar2;
  undefined4 in_register_00005004;
  undefined4 in_register_00005024;
  undefined4 in_register_00005044;
  float local_54;
  float fStack_50;
  float local_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  local_54 = param_2;
  fStack_50 = param_3;
  local_4c = param_4;
  uVar2 = (decltype(uVar2))cocos2d_GLProgram_updateUniformLocation(self,param_1,&local_54,0xc);
  if ((uVar2 & 1) != 0) {
    glUniform3f(CONCAT44(in_register_00005004,param_2),CONCAT44(in_register_00005024,param_3),
                CONCAT44(in_register_00005044,param_4),param_1);
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith3f(0x76c06cUL, (void *)static_cast<void (*)(GLProgram *, int, float, float, float)>(&cocos2d_GLProgram_setUniformLocationWith3f__0x86c06c));
