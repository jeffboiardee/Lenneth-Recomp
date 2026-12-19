#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawRect @ 0x4aa194

/* GWindowManager_drawRect(int, int, int, int, int, bool) */

void GWindowManager_drawRect(int param_1,int param_2,int param_3,int param_4,int param_5,bool param_6)

{
  long lVar1;
  long *plVar2;
  float local_58;
  float fStack_54;
  float local_50;
  float fStack_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  xpLibgpu_Ps1ToCocosPosWH((float)param_1,
             (float)(int)(param_2 + (uint)(*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) == 2) * -0x10),
             &fStack_4c,&local_50);
  xpLibgpu_Ps1ToCocosPosWH((float)param_3,(float)param_4,&fStack_54,&local_58);
  plVar2 = (long *)WindowManager_getInstance();
  WindowManager_WINDOW_DATA_drawRect((WINDOW_DATA *)(*plVar2 + (long)(int)(intptr_t)plVar2[4] * 0x140),(int)fStack_4c,(int)local_50,
             (int)fStack_54,(int)local_58,param_5,param_6);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_GWindowManager_drawRect(0x3aa194UL, (void *)static_cast<void (*)(int, int, int, int, int, bool)>(&GWindowManager_drawRect));
