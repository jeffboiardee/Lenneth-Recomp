#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createRetryYesNoButton @ 0x4bf130

/* CommonDialog_createRetryYesNoButton(char const*, char const*, char const*, int, int) */

void __thiscall
CommonDialog_createRetryYesNoButton(CommonDialog *self,char *param_1,char *param_2,char *param_3,int param_4,int param_5)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined *puVar4;
  CSprSSBP *pCVar5;
  StInfoSSAE *pSVar6;
  undefined8 *puVar7;
  CSSBPManager *pCVar8;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009e8680, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar3;
  if (320.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  CommonDialog_addLittleWindowUILine3(self,param_1,param_2,param_3);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bf1f0 to 004bf1f3 has its CatchHandler @ 004bf450 */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar4 = pCVar8;
  }
  pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
  pSVar6 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar5,"dlg_btn_retry",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  if (pSVar6 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"03_none",0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
    CSprSSBP_StInfoSSAE_BindTouch(pSVar6,-0x73,-0x20,0x73,0x20);
    CSprSSBP_StInfoSSAE_SetPos(pSVar6,770.0,463.0);
    uStack_78 = 0;
    local_80 = 0;
    uStack_68 = 0;
    uStack_70 = 0;
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
      puVar7 = (undefined8 *)(puVar1 + 4);
      puVar1[1] = (undefined8)(0);
      *puVar1 = (undefined8)(0);
      puVar1[3] = (undefined8)(0);
      puVar1[2] = (undefined8)(0);
      *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar7;
    }
    else {
      lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                  *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_80);
      puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    }
    puVar7[-4] = (undefined8)(pSVar6);
    *(undefined8 *)((long)puVar7 + -0x14) = 0;
    *(int *)(puVar7 + -3) = param_4;
    *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
    pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar4);
    if (pCVar8 == (CSSBPManager *)0x0) {
      pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bf308 to 004bf30b has its CatchHandler @ 004bf444 */
      CSSBPManager_CSSBPManager(pCVar8);
      *(CSSBPManager **)puVar4 = pCVar8;
    }
    pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
    pSVar6 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar5,"dlg_btn_cxl",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar6 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"03_none",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar6,-0x73,-0x20,0x73,0x20);
      CSprSSBP_StInfoSSAE_SetPos(pSVar6,510.0,463.0);
      uStack_78 = 0;
      local_80 = 0;
      uStack_68 = 0;
      uStack_70 = 0;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar7 = (undefined8 *)(puVar1 + 4);
        puVar1[1] = (undefined8)(0);
        *puVar1 = (undefined8)(0);
        puVar1[3] = (undefined8)(0);
        puVar1[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar7;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_80);
        puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      uVar3 = (decltype(uVar3))lift_load(&DAT_009c73a8, 0, 8);
      puVar7[-4] = (undefined8)(pSVar6);
      *(int *)(puVar7 + -3) = param_5;
      *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
      *(undefined8 *)((long)puVar7 + -0x14) = uVar3;
      *(int *)(((unsigned char *)self) + 0x254) = param_5;
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createRetryYesNoButton(0x3bf130UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, int, int)>(&CommonDialog_createRetryYesNoButton));
