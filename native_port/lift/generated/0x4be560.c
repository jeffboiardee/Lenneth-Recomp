#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLittleLine2RetryButton @ 0x4be560

/* CommonDialog_createLittleLine2RetryButton(char const*, char const*, int) */

void __thiscall
CommonDialog_createLittleLine2RetryButton(CommonDialog *self,char *param_1,char *param_2,int param_3)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined *puVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar5;
  CSSBPManager *this_02;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009e8670, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar3;
  if (320.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  CommonDialog_addLittleWindowUILine2(self,param_1,param_2);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004be610 to 004be613 has its CatchHandler @ 004be740 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar4 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_btn_ok",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"03_none",0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_01,1,false);
    CSprSSBP_StInfoSSAE_BindTouch(this_01,-0x73,-0x20,0x73,0x20);
    CSprSSBP_StInfoSSAE_SetPos(this_01,640.0,463.0);
    uStack_68 = 0;
    local_70 = 0;
    uStack_58 = 0;
    uStack_60 = 0;
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
      puVar5 = (undefined8 *)(puVar1 + 4);
      puVar1[1] = (undefined8)(0);
      *puVar1 = (undefined8)(0);
      puVar1[3] = (undefined8)(0);
      puVar1[2] = (undefined8)(0);
      *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar5;
    }
    else {
      lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                  *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_70);
      puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    }
    puVar5[-4] = (undefined8)(this_01);
    *(undefined8 *)((long)puVar5 + -0x14) = 0;
    *(int *)(puVar5 + -3) = param_3;
    *(undefined2 *)((long)puVar5 + -0xc) = 0x101;
    *(int *)(((unsigned char *)self) + 0x254) = param_3;
  }
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createLittleLine2RetryButton(0x3be560UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, int)>(&CommonDialog_createLittleLine2RetryButton));
