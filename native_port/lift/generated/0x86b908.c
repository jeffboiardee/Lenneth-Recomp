#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformLocationWith1i @ 0x86b908

/* cocos2d_GLProgram_setUniformLocationWith1i(int, int) */

void __thiscall
cocos2d_GLProgram_setUniformLocationWith1i__0x86b908(GLProgram *self,int param_1,int param_2)

{
  long lVar1;
  ulong uVar2;
  int local_2c;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_2c = param_2;
  uVar2 = (decltype(uVar2))cocos2d_GLProgram_updateUniformLocation(self,param_1,&local_2c,4);
  if ((uVar2 & 1) != 0) {
    glUniform1i(param_1,local_2c);
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformLocationWith1i(0x76b908UL, (void *)static_cast<void (*)(GLProgram *, int, int)>(&cocos2d_GLProgram_setUniformLocationWith1i__0x86b908));
