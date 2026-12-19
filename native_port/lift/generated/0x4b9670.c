#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// open @ 0x4b9670

/* CommonDialogWindowBase_open(int) */

void __thiscall CommonDialogWindowBase_open(CommonDialogWindowBase *self,int param_1)

{
  long lVar1;
  undefined *puVar2;
  Size *pSVar3;
  long *plVar4;
  undefined8 *puVar5;
  alignas(8) unsigned char aSStack_60[0x8];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  puVar5 = (undefined8 *)**(undefined8 **)(((unsigned char *)self) + 8);
  plVar4 = (long *)*puVar5;
  cocos2d_Size_Size((Size *)aSStack_60);
  puVar2 = (decltype(puVar2))lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[4];
  *(undefined1 *)(puVar5 + 3) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[8];
  *(undefined1 *)(puVar5 + 7) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[0xc];
  *(undefined1 *)(puVar5 + 0xb) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[0x10];
  *(undefined1 *)(puVar5 + 0xf) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  pSVar3 = (Size *)lift_icall((void *)(*plVar4 + 0x158), plVar4);
  lift_assign_blob((Size *)aSStack_60,pSVar3);
  lift_assign_blob((Size *)(puVar5 + 0x12),(Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[0x14];
  *(undefined1 *)(puVar5 + 0x13) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  pSVar3 = (Size *)lift_icall((void *)(*plVar4 + 0x158), plVar4);
  lift_assign_blob((Size *)aSStack_60,pSVar3);
  lift_assign_blob((Size *)(puVar5 + 0x16),(Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[0x18];
  *(undefined1 *)(puVar5 + 0x17) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  pSVar3 = (Size *)lift_icall((void *)(*plVar4 + 0x158), plVar4);
  lift_assign_blob((Size *)aSStack_60,pSVar3);
  lift_assign_blob((Size *)(puVar5 + 0x1a),(Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  plVar4 = (long *)puVar5[0x1c];
  *(undefined1 *)(puVar5 + 0x1b) = 1;
  cocos2d_Size_Size((Size *)aSStack_60);
  pSVar3 = (Size *)lift_icall((void *)(*plVar4 + 0x158), plVar4);
  lift_assign_blob((Size *)aSStack_60,pSVar3);
  lift_assign_blob((Size *)(puVar5 + 0x1e),(Size *)aSStack_60);
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24) = 0xff;
  *(undefined1 *)(puVar5 + 0x1f) = 1;
  plVar4 = (long *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8);
  *(undefined1 *)(*(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8) + 3) = 1;
  lift_icall((void *)(*plVar4 + 0x138), plVar4,puVar2);
  lift_icall((void *)(*plVar4 + 0x160), plVar4,1);
  lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  if (*(int *)(((unsigned char *)self) + 0x198) != 0) {
    plVar4 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
    lift_icall((void *)(*plVar4 + 0x138), plVar4,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
    plVar4 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
    lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  }
  *(undefined4 *)self = 1;
  *(int *)(((unsigned char *)self) + 0x3c) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x48) = 1;
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_open(0x3b9670UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, int)>(&CommonDialogWindowBase_open));
