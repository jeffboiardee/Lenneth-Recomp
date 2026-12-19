#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createMidEnemySelect @ 0x4c2a34

/* CommonDialog_createMidEnemySelect(char const*, char const*, int, int, int, int) */

void __thiscall
CommonDialog_createMidEnemySelect(CommonDialog *self,char *param_1,char *param_2,int param_3,int param_4,int param_5,
          int param_6)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  CSprSSBP *pCVar4;
  StInfoSSAE *pSVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  CSSBPManager *pCVar8;
  StInfoSSAE *local_a0;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e8688, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (420.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_a0 = (StInfoSSAE *)0x0;
  uStack_98 = 0xffffffff;
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c2af4 to 004c2af7 has its CatchHandler @ 004c2f78 */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar3 = pCVar8;
  }
  pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
  pSVar5 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar4,"dlg_m",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_a0 = (StInfoSSAE *)(pSVar5);
  if (pSVar5 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_enm",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar5) + 0xe78),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar5) + 0xec8),7);
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x12,param_1);
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x13,param_2);
    CSprSSBP_StInfoSSAE_SetPos(pSVar5,640.0,360.0);
    puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar6 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_a0);
    }
    else {
      puVar6[1] = (undefined8)(CONCAT44(uStack_94,uStack_98));
      *puVar6 = (undefined8)(local_a0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar6 + 2;
    }
    CommonDialog_addCustomCnaselButton(self,param_6,925.0,184.0);
    pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
    if (pCVar8 == (CSSBPManager *)0x0) {
      pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c2bf4 to 004c2bf7 has its CatchHandler @ 004c2f6c */
      CSSBPManager_CSSBPManager(pCVar8);
      *(CSSBPManager **)puVar3 = pCVar8;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
    pSVar5 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_enm01",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar5 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xeb,-0x27,0xeb,0x27);
      CSprSSBP_StInfoSSAE_SetPos(pSVar5,640.0,321.5);
      uStack_88 = 0;
      local_90 = 0;
      uStack_78 = 0;
      uStack_80 = 0;
      puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar6 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar7 = (undefined8 *)(puVar6 + 4);
        puVar6[1] = (undefined8)(0);
        *puVar6 = (undefined8)(0);
        puVar6[3] = (undefined8)(0);
        puVar6[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar7;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_90);
        puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      puVar7[-4] = (undefined8)(pSVar5);
      *(undefined8 *)((long)puVar7 + -0x14) = 0;
      *(int *)(puVar7 + -3) = param_3;
      *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
      pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
      if (pCVar8 == (CSSBPManager *)0x0) {
        pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c2d08 to 004c2d0b has its CatchHandler @ 004c2f60 */
        CSSBPManager_CSSBPManager(pCVar8);
        *(CSSBPManager **)puVar3 = pCVar8;
      }
      pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
      pSVar5 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_enm02",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar5 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xeb,-0x27,0xeb,0x27);
        CSprSSBP_StInfoSSAE_SetPos(pSVar5,640.0,407.5);
        uStack_88 = 0;
        local_90 = 0;
        uStack_78 = 0;
        uStack_80 = 0;
        puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        if ((void *)puVar6 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
          puVar7 = (undefined8 *)(puVar6 + 4);
          puVar6[1] = (undefined8)(0);
          *puVar6 = (undefined8)(0);
          puVar6[3] = (undefined8)(0);
          puVar6[2] = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar7;
        }
        else {
          lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                      *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_90);
          puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        }
        puVar7[-4] = (undefined8)(pSVar5);
        *(undefined8 *)((long)puVar7 + -0x14) = 0;
        *(int *)(puVar7 + -3) = param_4;
        *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
        pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
        if (pCVar8 == (CSSBPManager *)0x0) {
          pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c2e1c to 004c2e1f has its CatchHandler @ 004c2f54 */
          CSSBPManager_CSSBPManager(pCVar8);
          *(CSSBPManager **)puVar3 = pCVar8;
        }
        pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
        pSVar5 = (StInfoSSAE *)
                 CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_enm03",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                            *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
        if (pSVar5 != (StInfoSSAE *)0x0) {
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
          CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
          CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xeb,-0x27,0xeb,0x27);
          CSprSSBP_StInfoSSAE_SetPos(pSVar5,640.0,492.5);
          uStack_88 = 0;
          local_90 = 0;
          uStack_78 = 0;
          uStack_80 = 0;
          puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          if ((void *)puVar6 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
            puVar7 = (undefined8 *)(puVar6 + 4);
            puVar6[1] = (undefined8)(0);
            *puVar6 = (undefined8)(0);
            puVar6[3] = (undefined8)(0);
            puVar6[2] = (undefined8)(0);
            *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar7;
          }
          else {
            lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                        *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_90);
            puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          }
          puVar7[-4] = (undefined8)(pSVar5);
          *(undefined8 *)((long)puVar7 + -0x14) = 0;
          *(int *)(puVar7 + -3) = param_5;
          *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
          *(int *)(((unsigned char *)self) + 0x254) = param_6;
        }
      }
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createMidEnemySelect(0x3c2a34UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, int, int, int, int)>(&CommonDialog_createMidEnemySelect));
