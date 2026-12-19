#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createMidTalent @ 0x4c24fc

/* CommonDialog_createMidTalent(bool, char const*, char const*, char const*, char const*, char
   const*, char const*, char const*, int, int) */

void __thiscall
CommonDialog_createMidTalent(CommonDialog *self,bool param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          char *param_6,char *param_7,char *param_8,int param_9,int param_10)

{
  char *pcVar1;
  long lVar2;
  undefined8 uVar3;
  undefined *puVar4;
  int iVar5;
  CSprSSBP *pCVar6;
  StInfoSSAE *pSVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  CSSBPManager *pCVar10;
  StInfoSSAE *local_b0;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009e8688, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar3;
  if (420.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  local_b0 = (StInfoSSAE *)0x0;
  pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  uStack_a8 = 0xffffffff;
  if (pCVar10 == (CSSBPManager *)0x0) {
    pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c25c4 to 004c25c7 has its CatchHandler @ 004c2a20 */
    CSSBPManager_CSSBPManager(pCVar10);
    *(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8) = pCVar10;
  }
  pCVar6 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar10,5);
  pSVar7 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar6,"dlg_m",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_b0 = (StInfoSSAE *)(pSVar7);
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"02_char",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xc48),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xc98),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xce8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xd38),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xd88),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xdd8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar7) + 0xe28),7);
    iVar5 = (int)(intptr_t)pSVar7;
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0xb,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0xc,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0xd,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0xe,param_5);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0xf,param_6);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x10,param_7);
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x11,param_8);
    FLabel_addPositionY(*(FLabel **)(((unsigned char *)pSVar7) + 0xd38),4.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar7) + 0xd88),14.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar7) + 0xdd8),-40.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar7) + 0xe28),-40.0);
    CSprSSBP_StInfoSSAE_SetPos(pSVar7,640.0,360.0);
    puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar8 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_b0);
    }
    else {
      puVar8[1] = (undefined8)(CONCAT44(uStack_a4,uStack_a8));
      *puVar8 = (undefined8)(local_b0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar8 + 2;
    }
    puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (pCVar10 == (CSSBPManager *)0x0) {
      pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c278c to 004c278f has its CatchHandler @ 004c2a14 */
      CSSBPManager_CSSBPManager(pCVar10);
      *(CSSBPManager **)puVar4 = pCVar10;
    }
    pCVar6 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar10,5);
    pcVar1 = (char *)("dlg_btn_rankup");
    if (!param_1) {
      pcVar1 = (char *)("dlg_btn_rankdwn");
    }
    pSVar7 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar6,pcVar1,*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar7 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"03_none",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar7,-0x73,-0x20,0x73,0x20);
      CSprSSBP_StInfoSSAE_SetPos(pSVar7,770.0,513.0);
      uStack_98 = 0;
      local_a0 = 0;
      uStack_88 = 0;
      uStack_90 = 0;
      puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar8 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar9 = (undefined8 *)(puVar8 + 4);
        puVar8[1] = (undefined8)(0);
        *puVar8 = (undefined8)(0);
        puVar8[3] = (undefined8)(0);
        puVar8[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar9;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_a0);
        puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
      puVar9[-4] = (undefined8)(pSVar7);
      *(undefined8 *)((long)puVar9 + -0x14) = 0;
      *(int *)(puVar9 + -3) = param_9;
      *(undefined2 *)((long)puVar9 + -0xc) = 0x101;
      pCVar10 = (CSSBPManager *)(*(CSSBPManager **)puVar4);
      if (pCVar10 == (CSSBPManager *)0x0) {
        pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c28c0 to 004c28c3 has its CatchHandler @ 004c2a08 */
        CSSBPManager_CSSBPManager(pCVar10);
        *(CSSBPManager **)puVar4 = pCVar10;
      }
      pCVar6 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar10,5);
      pSVar7 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar6,"dlg_btn_cxl",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar7 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"03_none",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,false);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar7,-0x73,-0x20,0x73,0x20);
        CSprSSBP_StInfoSSAE_SetPos(pSVar7,510.0,513.0);
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        if ((void *)puVar8 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
          puVar9 = (undefined8 *)(puVar8 + 4);
          puVar8[1] = (undefined8)(0);
          *puVar8 = (undefined8)(0);
          puVar8[3] = (undefined8)(0);
          puVar8[2] = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar9;
        }
        else {
          lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                      *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_a0);
          puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        }
        uVar3 = (decltype(uVar3))lift_load(&DAT_009c73a8, 0, 8);
        puVar9[-4] = (undefined8)(pSVar7);
        *(int *)(puVar9 + -3) = param_10;
        *(undefined2 *)((long)puVar9 + -0xc) = 0x101;
        *(undefined8 *)((long)puVar9 + -0x14) = uVar3;
        *(int *)(((unsigned char *)self) + 0x254) = param_10;
      }
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createMidTalent(0x3c24fcUL, (void *)static_cast<void (*)(CommonDialog *, bool, char *, char *, char *, char *, char *, char *, char *, int, int)>(&CommonDialog_createMidTalent));
