#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButtonInfo @ 0x4bbb40

/* CommonDialogButtons_addButtonInfo() */

undefined8 * __thiscall CommonDialogButtons_addButtonInfo(CommonDialogButtons *self)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 *puVar3;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  uStack_48 = 0;
  local_50 = 0;
  uStack_38 = 0;
  uStack_40 = 0;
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
                *)(((unsigned char *)self) + 0x10),(BUTTON_INFO *)&local_50);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return puVar3 + -4;
}


static lift_fn_register lift_reg_CommonDialogButtons_addButtonInfo(0x3bbb40UL, (void *)static_cast<undefined8 * (*)(CommonDialogButtons *)>(&CommonDialogButtons_addButtonInfo));
