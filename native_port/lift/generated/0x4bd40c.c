#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addCustomCnaselButton @ 0x4bd40c

/* CommonDialog_addCustomCnaselButton(int, float, float) */

void __thiscall
CommonDialog_addCustomCnaselButton(CommonDialog *self,int param_1,float param_2,float param_3)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined *puVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar5;
  CSSBPManager *this_02;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bd460 to 004bd463 has its CatchHandler @ 004bd58c */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar4 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_btn_close",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"03_none",0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_01,1,false);
    CSprSSBP_StInfoSSAE_BindTouch(this_01,-0x2d,-0x21,0x2d,0x21);
    CSprSSBP_StInfoSSAE_SetPos(this_01,param_2,param_3);
    uStack_78 = 0;
    local_80 = 0;
    uStack_68 = 0;
    uStack_70 = 0;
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
                  *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_80);
      puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    }
    uVar3 = (decltype(uVar3))lift_load(&DAT_009c73a8, 0, 8);
    puVar5[-4] = (undefined8)(this_01);
    *(undefined2 *)((long)puVar5 + -0xc) = 0x101;
    *(undefined8 *)((long)puVar5 + -0x14) = uVar3;
    *(int *)(puVar5 + -3) = param_1;
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_addCustomCnaselButton(0x3bd40cUL, (void *)static_cast<void (*)(CommonDialog *, int, float, float)>(&CommonDialog_addCustomCnaselButton));
