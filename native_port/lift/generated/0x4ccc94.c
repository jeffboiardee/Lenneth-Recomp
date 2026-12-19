#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setColor @ 0x4ccc94

/* FontCharManager_CHAR_DATA_setColor(unsigned int) */

void __thiscall FontCharManager_CHAR_DATA_setColor(CHAR_DATA *self,uint param_1)

{
  long lVar1;
  long *plVar2;
  alignas(8) unsigned char aCStack_40[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if ((*(uint *)(((unsigned char *)self) + 0x98) != (param_1 | 0xff000000)) || ((*(unsigned char *)lift_load(&PTR_s_ini_00bc31c8, 0, 8)) != '\0')) {
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
    if (plVar2 != (long *)0x0) {
      cocos2d_Color3B_Color3B((Color3B *)aCStack_40,(uchar)(param_1 >> 0x10),(uchar)(param_1 >> 8),(uchar)param_1);
      lift_icall((void *)(*plVar2 + 0x4b0), plVar2,aCStack_40);
    }
    *(uint *)(((unsigned char *)self) + 0x98) = param_1 | 0xff000000;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setColor(0x3ccc94UL, (void *)static_cast<void (*)(CHAR_DATA *, uint)>(&FontCharManager_CHAR_DATA_setColor));
