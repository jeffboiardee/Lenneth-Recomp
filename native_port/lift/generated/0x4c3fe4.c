#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createAutoItemSetLine2 @ 0x4c3fe4

/* CommonDialog_createAutoItemSetLine2(char const*, char const*, char const*, char const*, char
   const*, char const*, char const*, char const*, char const*, int, int, int) */

void __thiscall
CommonDialog_createAutoItemSetLine2(CommonDialog *self,char *param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          char *param_6,char *param_7,char *param_8,char *param_9,int param_10,int param_11,
          int param_12)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  int iVar4;
  CSprSSBP *pCVar5;
  StInfoSSAE *pSVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  CSSBPManager *pCVar9;
  StInfoSSAE *local_b0;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_78;
  
  lVar1 = tpidr_el0;
  local_78 = *(long *)(lVar1 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e86b0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (489.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_b0 = (StInfoSSAE *)0x0;
  uStack_a8 = 0xffffffff;
  pCVar9 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar9 == (CSSBPManager *)0x0) {
    pCVar9 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c40b0 to 004c40b3 has its CatchHandler @ 004c45b8 */
    CSSBPManager_CSSBPManager(pCVar9);
    *(CSSBPManager **)puVar3 = pCVar9;
  }
  pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar9,5);
  pSVar6 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar5,"dlg_l_02_autoitem",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_b0 = (StInfoSSAE *)(pSVar6);
  if (pSVar6 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"02_autoitem",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0x8d8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0x928),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0x978),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0x9c8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xa18),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xa68),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xab8),4);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xb08),4);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xb58),4);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xba8),1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xbf8),1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xc48),7);
    iVar4 = (int)(intptr_t)pSVar6;
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x0,param_1);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x1,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x2,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x3,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x4,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x5,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x6,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x7,param_5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x8,param_6);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x9,param_7);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xa,param_8);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xb,param_9);
    FLabel_addPositionY(*(FLabel **)(((unsigned char *)pSVar6) + 0x8d8),4.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar6) + 0xab8),-12.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar6) + 0xb08),-12.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar6) + 0xb58),-12.0);
    FLabel_addPositionY(*(FLabel **)(((unsigned char *)pSVar6) + 0xbf8),1.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar6) + 0xc48),-8.0);
    CSprSSBP_StInfoSSAE_SetPos(pSVar6,640.0,360.0);
    uStack_a8 = 100;
    puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_b0);
    }
    else {
      puVar7[1] = (undefined8)(CONCAT44(uStack_a4,100));
      *puVar7 = (undefined8)(local_b0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar7 + 2;
    }
    puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    CommonDialog_addCustomCnaselButton(self,param_10,1030.0,150.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_10;
    pCVar9 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
    if (pCVar9 == (CSSBPManager *)0x0) {
      pCVar9 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c434c to 004c434f has its CatchHandler @ 004c45b4 */
      CSSBPManager_CSSBPManager(pCVar9);
      *(CSSBPManager **)puVar3 = pCVar9;
    }
    pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar9,5);
    pSVar6 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar5,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar6 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"03_r_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"04_r_tap",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar6,0,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar6,-0x20,-0x2a,0x20,0x2a);
      CSprSSBP_StInfoSSAE_SetPos(pSVar6,789.0,537.0);
      uStack_98 = 0;
      local_a0 = 0;
      uStack_88 = 0;
      uStack_90 = 0;
      puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar7 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar8 = (undefined8 *)(puVar7 + 4);
        puVar7[1] = (undefined8)(0);
        *puVar7 = (undefined8)(0);
        puVar7[3] = (undefined8)(0);
        puVar7[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar8;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_a0);
        puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      uVar2 = (decltype(uVar2))lift_load(&DAT_009cada0, 0, 8);
      puVar8[-4] = (undefined8)(pSVar6);
      *(undefined2 *)((long)puVar8 + -0xc) = 0x101;
      *(undefined8 *)((long)puVar8 + -0x14) = uVar2;
      *(int *)(puVar8 + -3) = param_11;
      puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
      pCVar9 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar9 == (CSSBPManager *)0x0) {
        pCVar9 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c4474 to 004c4477 has its CatchHandler @ 004c45b0 */
        CSSBPManager_CSSBPManager(pCVar9);
        *(CSSBPManager **)puVar3 = pCVar9;
      }
      pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar9,5);
      pSVar6 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar5,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar6 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"01_l_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"02_l_tap",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar6,0,false);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar6,-0x20,-0x2a,0x20,0x2a);
        CSprSSBP_StInfoSSAE_SetPos(pSVar6,493.0,537.0);
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        if ((void *)puVar7 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
          puVar8 = (undefined8 *)(puVar7 + 4);
          puVar7[1] = (undefined8)(0);
          *puVar7 = (undefined8)(0);
          puVar7[3] = (undefined8)(0);
          puVar7[2] = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar8;
        }
        else {
          lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                      *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_a0);
          puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        }
        puVar8[-4] = (undefined8)(pSVar6);
        *(undefined8 *)((long)puVar8 + -0x14) = uVar2;
        *(undefined2 *)((long)puVar8 + -0xc) = 0x101;
        *(int *)(puVar8 + -3) = param_12;
      }
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createAutoItemSetLine2(0x3c3fe4UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, char *, char *, char *, char *, char *, char *, int, int, int)>(&CommonDialog_createAutoItemSetLine2));
