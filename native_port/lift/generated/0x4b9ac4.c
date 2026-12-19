#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// windowCreateCorner @ 0x4b9ac4

/* CommonDialogWindowBase_windowCreateCorner(CommonDialogWindowBase::PARTS_DATA*, int, int, int,
   int) */

void CommonDialogWindowBase_windowCreateCorner(PARTS_DATA *param_1,int param_2,int param_3,int param_4,int param_5)

{
  long lVar1;
  Size *pSVar2;
  undefined8 *puVar3;
  long *plVar4;
  alignas(8) unsigned char aSStack_50[0x8];
  long local_48;
  
  puVar3 = (undefined8 *)(ulong)(uint)param_2;
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  plVar4 = (long *)*puVar3;
  cocos2d_Size_Size((Size *)aSStack_50);
  switch(param_3) {
  case 4:
  case 5:
  case 6:
  case 7:
    pSVar2 = (Size *)lift_icall((void *)(*plVar4 + 0x158), plVar4);
    lift_assign_blob((Size *)aSStack_50,pSVar2);
    lift_assign_blob((Size *)(puVar3 + 2),(Size *)aSStack_50);
  }
  lift_icall((void *)(*plVar4 + 0x138), plVar4,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(int *)(*(long *)(((unsigned char *)param_1) + 8) + 0x24) = param_4;
  *(undefined1 *)(puVar3 + 3) = 1;
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_windowCreateCorner(0x3b9ac4UL, (void *)static_cast<void (*)(PARTS_DATA *, int, int, int, int)>(&CommonDialogWindowBase_windowCreateCorner));
