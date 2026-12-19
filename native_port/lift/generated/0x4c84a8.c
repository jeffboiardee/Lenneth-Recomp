#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createRestMain @ 0x4c84a8

/* CommonDialog_createRestMain(char const*, char const*, int, int, int, int, int) */

void __thiscall
CommonDialog_createRestMain(CommonDialog *self,char *param_1,char *param_2,int param_3,int param_4,int param_5,
          int param_6,int param_7)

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
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e86b0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (489.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_a0 = (StInfoSSAE *)0x0;
  uStack_98 = 0xffffffff;
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c8570 to 004c8573 has its CatchHandler @ 004c8ba8 */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar3 = pCVar8;
  }
  pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
  pSVar5 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar4,"dlg_l_05_rest",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_a0 = (StInfoSSAE *)(pSVar5);
  if (pSVar5 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"05_rest",0);
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x0,param_1);
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1,param_2);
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
    CommonDialog_addCustomCnaselButton(self,param_3,1030.0,150.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_3;
    pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
    if (pCVar8 == (CSSBPManager *)0x0) {
      pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c865c to 004c865f has its CatchHandler @ 004c8b9c */
      CSSBPManager_CSSBPManager(pCVar8);
      *(CSSBPManager **)puVar3 = pCVar8;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
    pSVar5 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_rest01",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar5 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,0,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xb8,-0x43,0xb8,0x43);
      CSprSSBP_StInfoSSAE_SetPos(pSVar5,441.0,337.0);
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
                    /* try { // try from 004c8784 to 004c8787 has its CatchHandler @ 004c8b90 */
        CSSBPManager_CSSBPManager(pCVar8);
        *(CSSBPManager **)puVar3 = pCVar8;
      }
      pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
      pSVar5 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_rest02",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar5 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
        if (param_5 == -1) {
          CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,2,false);
        }
        else {
          CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
          CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,0,false);
          ((unsigned char *)pSVar5)[6] = (unsigned char)0x1;
        }
        ((unsigned char *)pSVar5)[5] = (unsigned char)(param_5 != -1);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xb8,-0x43,0xb8,0x43);
        CSprSSBP_StInfoSSAE_SetPos(pSVar5,838.0,337.0);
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
        pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
        if (pCVar8 == (CSSBPManager *)0x0) {
          pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c88d8 to 004c88db has its CatchHandler @ 004c8b84 */
          CSSBPManager_CSSBPManager(pCVar8);
          *(CSSBPManager **)puVar3 = pCVar8;
        }
        pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
        pSVar5 = (StInfoSSAE *)
                 CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_rest03",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                            *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
        if (pSVar5 != (StInfoSSAE *)0x0) {
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
          CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
          if (param_6 == -1) {
            CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,2,false);
          }
          else {
            CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
            CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,0,false);
            ((unsigned char *)pSVar5)[6] = (unsigned char)0x1;
          }
          ((unsigned char *)pSVar5)[5] = (unsigned char)(param_6 != -1);
          CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xb8,-0x43,0xb8,0x43);
          CSprSSBP_StInfoSSAE_SetPos(pSVar5,441.0,489.0);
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
          *(int *)(puVar7 + -3) = param_6;
          *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
          pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
          if (pCVar8 == (CSSBPManager *)0x0) {
            pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c8a2c to 004c8a2f has its CatchHandler @ 004c8b78 */
            CSSBPManager_CSSBPManager(pCVar8);
            *(CSSBPManager **)puVar3 = pCVar8;
          }
          pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,5);
          pSVar5 = (StInfoSSAE *)
                   CSprSSBP_CreateSSAE(pCVar4,"dlg_btn_rest04",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                              *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
          if (pSVar5 != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
            CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
            CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_none",0);
            CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar5,1,false);
            CSprSSBP_StInfoSSAE_ChangeAnime(pSVar5,0,false);
            CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0xb8,-0x43,0xb8,0x43);
            CSprSSBP_StInfoSSAE_SetPos(pSVar5,838.0,489.0);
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
            *(int *)(puVar7 + -3) = param_7;
            *(undefined2 *)((long)puVar7 + -0xc) = 0x101;
          }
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


static lift_fn_register lift_reg_CommonDialog_createRestMain(0x3c84a8UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, int, int, int, int, int)>(&CommonDialog_createRestMain));
