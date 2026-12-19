#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4ae35c

/* WindowManager_PARTS_DATA_update(int, int, int) */

void __thiscall
WindowManager_PARTS_DATA_update(PARTS_DATA *self,int param_1,int param_2,int param_3)

{
  long lVar1;
  long *plVar2;
  float local_40;
  float fStack_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_icall((void *)(**(long **)((unsigned char *)self) + 0x480), *(long **)self,param_1);
  plVar2 = (long *)(*(long **)self);
  if (plVar2 != (long *)0x0) {
    local_40 = (float)param_2;
    fStack_3c = 719.0 - (float)param_3;
                    /* try { // try from 004ae3c4 to 004ae3cb has its CatchHandler @ 004ae3f4 */
    lift_icall((void *)(*plVar2 + 0x98), plVar2,&local_40);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_update(0x3ae35cUL, (void *)static_cast<void (*)(PARTS_DATA *, int, int, int)>(&WindowManager_PARTS_DATA_update));
