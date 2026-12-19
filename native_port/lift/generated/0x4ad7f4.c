#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButton2 @ 0x4ad7f4

/* WindowManager_ButtonDataMgr_addButton2(int, char const*, char const*, int, int, int, int,
   WindowManager::SCROLL_BUTTON_TYPE, unsigned int) */

void __thiscall
WindowManager_ButtonDataMgr_addButton2(ButtonDataMgr *self,int param_1,char *param_2,char *param_3,int param_4,int param_5,
          int param_6,int param_7,undefined4 param_9,uint param_10)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  int local_60;
  int iStack_5c;
  int local_58;
  int iStack_54;
  char *local_50;
  char *pcStack_48;
  int local_3c;
  long local_38;
  
  lVar3 = tpidr_el0;
  local_38 = *(long *)(lVar3 + 0x28);
  local_60 = param_7;
  iStack_5c = param_6;
  local_58 = param_5;
  iStack_54 = param_4;
  local_50 = (char *)(param_3);
  pcStack_48 = (char *)(param_2);
  local_3c = param_1;
  if (*(long *)self != 0) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x10);
    if (uVar1 < *(ulong *)(((unsigned char *)self) + 0x18)) {
                    /* try { // try from 004ad868 to 004ad873 has its CatchHandler @ 004ad8f8 */
      WindowManager_BUTTON_DATA_BUTTON_DATA((BUTTON_DATA *)(float)param_4,(float)param_5,(float)param_6,(float)param_7,uVar1,
                 *(long *)self,param_1,param_2,param_3,param_9,param_10);
      *(ulong *)(((unsigned char *)self) + 0x10) = uVar1 + 0x48;
      iVar2 = *(int *)(((unsigned char *)self) + 0x24);
    }
    else {
      std::
      vector<WindowManager::BUTTON_DATA,std::allocator<WindowManager::BUTTON_DATA>>::
      __emplace_back_slow_path<ScrollModule*&,int&,char_const*&,char_const*&,int&,int&,int&,int&,WindowManager::SCROLL_BUTTON_TYPE&,unsigned int&>
                ((void
                  *)(((unsigned char *)self) + 8),(ScrollModule **)self,&local_3c,&pcStack_48,&local_50,&iStack_54,
                 &local_58,&iStack_5c,&local_60,(SCROLL_BUTTON_TYPE *)&param_9,&param_10);
      iVar2 = *(int *)(((unsigned char *)self) + 0x24);
    }
    if (iVar2 == 0) {
      *(int *)(((unsigned char *)self) + 0x24) = local_60;
    }
  }
  if (*(long *)(lVar3 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_addButton2(0x3ad7f4UL, (void *)static_cast<void (*)(ButtonDataMgr *, int, char *, char *, int, int, int, int, undefined4, uint)>(&WindowManager_ButtonDataMgr_addButton2));
