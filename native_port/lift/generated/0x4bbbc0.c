#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButtonOne @ 0x4bbbc0

/* CommonDialogButtons_addButtonOne(char const*, int, float, float, int, bool) */

void __thiscall
CommonDialogButtons_addButtonOne(CommonDialogButtons *self,char *param_1,int param_2,float param_3,float param_4,
          int param_5,bool param_6)

{
  undefined8 *puVar1;
  long lVar2;
  StInfoSSAE *this_00;
  undefined8 *puVar3;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  uStack_88 = 0;
  local_90 = 0;
  uStack_78 = 0;
  uStack_80 = 0;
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
                *)(((unsigned char *)self) + 0x10),(BUTTON_INFO *)&local_90);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  }
  this_00 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 8),(char *)0x0,
                       param_5 + *(int *)(*(long *)((unsigned char *)self) + 0x44) + 0xffff,
                       *(Node **)(*(long *)((unsigned char *)self) + 0x18));
  puVar3[-4] = (undefined8)(this_00);
  if (this_00 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_00,param_1,0);
    CSprSSBP_StInfoSSAE_SetPos((StInfoSSAE *)puVar3[-4],param_3,param_4);
    CSprSSBP_StInfoSSAE_BindTouch((StInfoSSAE *)puVar3[-4],-0x20,-0x20,0x40,0x20);
    *(bool *)((long)puVar3 + -0xc) = param_6;
    *(int *)(puVar3 + -3) = param_2;
  }
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_addButtonOne(0x3bbbc0UL, (void *)static_cast<void (*)(CommonDialogButtons *, char *, int, float, float, int, bool)>(&CommonDialogButtons_addButtonOne));
