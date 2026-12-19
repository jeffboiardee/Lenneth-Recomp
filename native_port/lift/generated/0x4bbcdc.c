#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addCustomButton @ 0x4bbcdc

/* CommonDialogButtons_addCustomButton(CSprSSBP::StInfoSSAE*, int, int, int) */

void __thiscall
CommonDialogButtons_addCustomButton(CommonDialogButtons *self,StInfoSSAE *param_1,int param_2,int param_3,int param_4)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 *puVar3;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  uStack_68 = 0;
  local_70 = 0;
  uStack_58 = 0;
  uStack_60 = 0;
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x20)) {
    puVar3 = (undefined8 *)(puVar1 + 4);
    puVar1[1] = (undefined8)(0);
    *puVar1 = (undefined8)(0);
    puVar1[3] = (undefined8)(0);
    puVar1[2] = (undefined8)(0);
    *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar3;
  }
  else {
    lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                *)(((unsigned char *)self) + 0x10),(BUTTON_INFO *)&local_70);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  }
  *(int *)(puVar3 + -3) = param_3;
  *(int *)((long)puVar3 + -0x14) = param_4;
  puVar3[-4] = (undefined8)(param_1);
  *(int *)(puVar3 + -2) = param_2;
  *(undefined2 *)((long)puVar3 + -0xc) = 0x101;
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_addCustomButton(0x3bbcdcUL, (void *)static_cast<void (*)(CommonDialogButtons *, StInfoSSAE *, int, int, int)>(&CommonDialogButtons_addCustomButton));
