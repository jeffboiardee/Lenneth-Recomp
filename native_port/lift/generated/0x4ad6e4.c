#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButton @ 0x4ad6e4

/* WindowManager_ButtonDataMgr_addButton(int, char const*, int, int, int, int,
   WindowManager::SCROLL_BUTTON_TYPE, unsigned int) */

void __thiscall
WindowManager_ButtonDataMgr_addButton(ButtonDataMgr *self,int param_1,char *param_2,int param_3,int param_4,int param_5,
          int param_6,undefined4 param_8,uint param_9)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  _func_decltype_nullptr *local_68;
  undefined4 local_5c;
  int local_58;
  int iStack_54;
  int local_50;
  int iStack_4c;
  char *local_48;
  int local_3c;
  long local_38;
  
  lVar3 = tpidr_el0;
  local_38 = *(long *)(lVar3 + 0x28);
  local_5c = param_8;
  local_58 = param_6;
  iStack_54 = param_5;
  local_50 = param_4;
  iStack_4c = param_3;
  local_48 = (char *)(param_2);
  local_3c = param_1;
  if (*(long *)self != 0) {
    local_68 = (_func_decltype_nullptr *)0x0;
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x10);
    if (uVar1 < *(ulong *)(((unsigned char *)self) + 0x18)) {
                    /* try { // try from 004ad754 to 004ad767 has its CatchHandler @ 004ad7ec */
      WindowManager_BUTTON_DATA_BUTTON_DATA((BUTTON_DATA *)(float)param_3,(float)param_4,(float)param_5,(float)param_6,uVar1,
                 *(long *)self,param_1,param_2,0,param_8,param_9);
      *(ulong *)(((unsigned char *)self) + 0x10) = uVar1 + 0x48;
      iVar2 = *(int *)(((unsigned char *)self) + 0x24);
    }
    else {
      std::
      vector<WindowManager::BUTTON_DATA,std::allocator<WindowManager::BUTTON_DATA>>::
      __emplace_back_slow_path<ScrollModule*&,int&,char_const*&,decltype(nullptr),int&,int&,int&,int&,WindowManager::SCROLL_BUTTON_TYPE&,unsigned int&>
                ((void
                  *)(((unsigned char *)self) + 8),(ScrollModule **)self,&local_3c,&local_48,&local_68,&iStack_4c,
                 &local_50,&iStack_54,&local_58,(SCROLL_BUTTON_TYPE *)&local_5c,&param_9);
      iVar2 = *(int *)(((unsigned char *)self) + 0x24);
    }
    if (iVar2 == 0) {
      *(int *)(((unsigned char *)self) + 0x24) = local_58;
    }
  }
  if (*(long *)(lVar3 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_addButton(0x3ad6e4UL, (void *)static_cast<void (*)(ButtonDataMgr *, int, char *, int, int, int, int, undefined4, uint)>(&WindowManager_ButtonDataMgr_addButton));
