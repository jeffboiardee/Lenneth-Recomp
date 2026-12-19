#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
// applyAttributes @ 0x873adc

/* cocos2d_GLProgramState_applyAttributes(bool) */

void __thiscall cocos2d_GLProgramState_applyAttributes__0x873adc(GLProgramState *self,bool param_1)

{
  long lVar1;
  long *plVar2;
  long *plVar3;
  long local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_GLProgramState_updateUniformsAndAttributes(self);
  if (*(uint *)(((unsigned char *)self) + 0xb4) != 0) {
    if (param_1) {
      cocos2d_GL_enableVertexAttribs(*(uint *)(((unsigned char *)self) + 0xb4));
      plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x70));
    }
    else {
      plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x70));
    }
    for (; plVar3 != (long *)0x0; plVar3 = (long *)*plVar3) {
      while (*(char *)((long)plVar3 + 0x31) != '\0') {
        if ((char)plVar3[6] == '\0') {
          glVertexAttribPointer
                    (*(undefined4 *)plVar3[5],(int)(intptr_t)plVar3[7],*(undefined4 *)((long)plVar3 + 0x3c),
                     (char)plVar3[8],*(undefined4 *)((long)plVar3 + 0x44),plVar3[9]);
          break;
        }
        local_40 = plVar3[5];
        plVar2 = (long *)(*(long **)(plVar3[7] + 0x20));
        if (plVar2 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
          FUN_0040ea94();
        }
        lift_icall((void *)(*plVar2 + 0x30), plVar2,&local_40);
        plVar3 = (long *)*plVar3;
        if (plVar3 == (long *)0x0) goto LAB_00873b90;
      }
    }
  }
LAB_00873b90:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_applyAttributes(0x773adcUL, (void *)static_cast<void (*)(GLProgramState *, bool)>(&cocos2d_GLProgramState_applyAttributes__0x873adc));
