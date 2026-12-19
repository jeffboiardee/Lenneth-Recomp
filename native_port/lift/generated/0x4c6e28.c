#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_004ca4f4(...);
// createAtomWin @ 0x4c6e28

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CommonDialog_createAtomWin(int, int, char const*, char const*, char const*, char const*, char
   const*, char const*, char const*, char const*, char const*, int, int, int, int) */

void __thiscall
CommonDialog_createAtomWin(CommonDialog *self,int param_1,int param_2,char *param_3,char *param_4,char *param_5,
          char *param_6,char *param_7,char *param_8,char *param_9,char *param_10,char *param_11,
          int param_12,int param_13,int param_14,int param_15)

{
  ulong uVar1;
  char *pcVar2;
  long lVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  CSprSSBP *pCVar8;
  StInfoSSAE *pSVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  CSSBPManager *pCVar12;
    alignas(8) unsigned char frame_d8[0x18];
  StInfoSSAE *local_c0;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
    alignas(8) unsigned char frame_b0[0x18];
  undefined8 uStack_98;
  char acStack_88 [16];
  long local_78;
  
  lVar3 = tpidr_el0;
  local_78 = *(long *)(lVar3 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar4 = (decltype(uVar4))lift_load(&_DAT_009e86d8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar4;
  if (680.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_c0 = (StInfoSSAE *)0x0;
  uStack_b8 = 0xffffffff;
  pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar12 == (CSSBPManager *)0x0) {
    pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c6ef0 to 004c6ef3 has its CatchHandler @ 004c76ec */
    CSSBPManager_CSSBPManager(pCVar12);
    *(CSSBPManager **)puVar5 = pCVar12;
  }
  pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,5);
  pSVar9 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar8,"dlg_ll",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_c0 = (StInfoSSAE *)(pSVar9);
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"01",0);
    iVar7 = (int)(intptr_t)pSVar9;
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x0,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x1,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x2,param_5);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x3,param_6);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x4,param_7);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x5,param_8);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x6,param_9);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x7,param_10);
    CSprSSBP_StInfoSSAE_SetString(iVar7,(char *)0x8,param_11);
    uStack_b8 = 100;
    CSprSSBP_StInfoSSAE_SetPos(pSVar9,640.0,360.0);
    puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar10 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_c0);
    }
    else {
      puVar10[1] = (undefined8)(CONCAT44(uStack_b4,uStack_b8));
      *puVar10 = (undefined8)(local_c0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar10 + 2;
    }
    puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    CommonDialog_addCustomYesButton(self,param_12,770.0,643.0);
    CommonDialog_addCustomNoButton(self,param_13,510.0,643.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_13;
    pCVar12 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
    if (pCVar12 == (CSSBPManager *)0x0) {
      pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c70ac to 004c70af has its CatchHandler @ 004c76e8 */
      CSSBPManager_CSSBPManager(pCVar12);
      *(CSSBPManager **)puVar5 = pCVar12;
    }
    pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,5);
    pSVar9 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar8,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"01_l_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"02_l_tap",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar9,0,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar9,-0x20,-0x2a,0x20,0x2a);
      CSprSSBP_StInfoSSAE_SetPos(pSVar9,492.0,375.0);
      (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
      (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
      uStack_98 = 0;
      (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
      puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar10 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar11 = (undefined8 *)(puVar10 + 4);
        puVar10[1] = (undefined8)(0);
        *puVar10 = (undefined8)(0);
        puVar10[3] = (undefined8)(0);
        puVar10[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar11;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
        puVar11 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      uVar4 = (decltype(uVar4))lift_load(&DAT_009cada0, 0, 8);
      puVar11[-4] = (undefined8)(pSVar9);
      *(undefined2 *)((long)puVar11 + -0xc) = 0x101;
      *(undefined8 *)((long)puVar11 + -0x14) = uVar4;
      *(int *)(puVar11 + -3) = param_15;
      pCVar12 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
      if (pCVar12 == (CSSBPManager *)0x0) {
        pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c71c8 to 004c71cb has its CatchHandler @ 004c76dc */
        CSSBPManager_CSSBPManager(pCVar12);
        *(CSSBPManager **)puVar5 = pCVar12;
      }
      pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,5);
      pSVar9 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar8,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar9 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"03_r_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar9,"04_r_tap",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar9,0,false);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar9,-0x20,-0x2a,0x20,0x2a);
        CSprSSBP_StInfoSSAE_SetPos(pSVar9,789.0,375.0);
        (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
        (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
        uStack_98 = 0;
        (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
        puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        if ((void *)puVar10 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
          puVar11 = (undefined8 *)(puVar10 + 4);
          puVar10[1] = (undefined8)(0);
          *puVar10 = (undefined8)(0);
          puVar10[3] = (undefined8)(0);
          puVar10[2] = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar11;
        }
        else {
          lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                      *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
          puVar11 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        }
        puVar11[-4] = (undefined8)(pSVar9);
        *(undefined8 *)((long)puVar11 + -0x14) = uVar4;
        *(undefined2 *)((long)puVar11 + -0xc) = 0x101;
        *(int *)(puVar11 + -3) = param_14;
        pCVar12 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
        if (pCVar12 == (CSSBPManager *)0x0) {
          pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c72e0 to 004c72e3 has its CatchHandler @ 004c76d0 */
          CSSBPManager_CSSBPManager(pCVar12);
          *(CSSBPManager **)puVar5 = pCVar12;
        }
        pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,5);
        pSVar9 = (StInfoSSAE *)
                 CSprSSBP_CreateSSAE(pCVar8,"dlg_icon_item",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                            *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
        if (pSVar9 != (StInfoSSAE *)0x0) {
          lift_string_lift_string(((lift_string *)frame_d8),"");
          puVar6 = (decltype(puVar6))lift_load(&PTR_ItemInitData_00bc3af0, 0, 8);
          if ((byte)(*(unsigned char **)&PTR_ItemInitData_00bc3af0)[(long)param_1 * 0x20 + -1] < 10) {
                    /* try { // try from 004c7348 to 004c735b has its CatchHandler @ 004c76f8 */
            lift_string_append(((lift_string *)frame_d8),"0",1);
                    /* try { // try from 004c735c to 004c7377 has its CatchHandler @ 004c76e4 */
            FUN_004ca4f4(acStack_88);
            lift_string_lift_string
                      ((lift_string
                        *)((ulong *)((char *)frame_b0 + 0x0)),acStack_88);
            uVar1 = (*((ulong *)((char *)frame_b0 + 0x0))) >> 1 & 0x7f;
            pcVar2 = (char *)((ulong)((ulong *)((char *)frame_b0 + 0x0)) | 1);
            if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
              uVar1 = (*((ulong *)((char *)frame_b0 + 0x8)));
              pcVar2 = (*((char **)((char *)frame_b0 + 0x10)));
            }
                    /* try { // try from 004c7394 to 004c739b has its CatchHandler @ 004c76a0 */
            lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
          }
          else {
                    /* try { // try from 004c73a0 to 004c73bb has its CatchHandler @ 004c76e0 */
            FUN_004ca4f4(acStack_88);
            lift_string_lift_string
                      ((lift_string
                        *)((ulong *)((char *)frame_b0 + 0x0)),acStack_88);
            uVar1 = (*((ulong *)((char *)frame_b0 + 0x0))) >> 1 & 0x7f;
            pcVar2 = (char *)((ulong)((ulong *)((char *)frame_b0 + 0x0)) | 1);
            if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
              uVar1 = (*((ulong *)((char *)frame_b0 + 0x8)));
              pcVar2 = (*((char **)((char *)frame_b0 + 0x10)));
            }
                    /* try { // try from 004c73d8 to 004c73df has its CatchHandler @ 004c769c */
            lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
          }
          if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
            lift_delete((*((char **)((char *)frame_b0 + 0x10))));
          }
          pcVar2 = (char *)((ulong)((lift_string *)frame_d8) | 1);
          if (((byte)((unsigned char *)frame_d8)[0] & 1) != 0) {
            pcVar2 = (*((char **)((char *)frame_d8 + 0x10)));
          }
                    /* try { // try from 004c7408 to 004c749b has its CatchHandler @ 004c76f8 */
          CSprSSBP_StInfoSSAE_AddAnime(pSVar9,pcVar2,0);
          CSprSSBP_StInfoSSAE_ChangeAnime(pSVar9,0,false);
          CSprSSBP_StInfoSSAE_SetPos(pSVar9,548.0,60.0);
          (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
          (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
          uStack_98 = 0;
          (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
          puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          if ((void *)puVar10 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
            puVar11 = (undefined8 *)(puVar10 + 4);
            puVar10[1] = (undefined8)(0);
            *puVar10 = (undefined8)(0);
            puVar10[3] = (undefined8)(0);
            puVar10[2] = (undefined8)(0);
            *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar11;
          }
          else {
            lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                        *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
            puVar11 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          }
          puVar11[-4] = (undefined8)(pSVar9);
          *(undefined4 *)(puVar11 + -2) = 0;
          *(undefined2 *)((long)puVar11 + -0xc) = 0x101;
          puVar11[-3] = (undefined8)(0xffffffff);
          pCVar12 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
          if (pCVar12 == (CSSBPManager *)0x0) {
            pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c74a0 to 004c74a3 has its CatchHandler @ 004c7690 */
            CSSBPManager_CSSBPManager(pCVar12);
            *(CSSBPManager **)puVar5 = pCVar12;
          }
                    /* try { // try from 004c74a8 to 004c7517 has its CatchHandler @ 004c76f8 */
          pCVar8 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,5);
          pSVar9 = (StInfoSSAE *)
                   CSprSSBP_CreateSSAE(pCVar8,"dlg_icon_item",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                              *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
          if (pSVar9 != (StInfoSSAE *)0x0) {
            lift_string_assign(((lift_string *)frame_d8),"",0);
            if ((byte)puVar6[(long)param_2 * 0x20 + -1] < 10) {
              lift_string_append(((lift_string *)frame_d8),"0",1);
                    /* try { // try from 004c7518 to 004c7533 has its CatchHandler @ 004c76d8 */
              FUN_004ca4f4(acStack_88);
              lift_string_lift_string
                        ((lift_string
                          *)((ulong *)((char *)frame_b0 + 0x0)),acStack_88);
              uVar1 = (*((ulong *)((char *)frame_b0 + 0x0))) >> 1 & 0x7f;
              pcVar2 = (char *)((ulong)((ulong *)((char *)frame_b0 + 0x0)) | 1);
              if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
                uVar1 = (*((ulong *)((char *)frame_b0 + 0x8)));
                pcVar2 = (*((char **)((char *)frame_b0 + 0x10)));
              }
                    /* try { // try from 004c7550 to 004c7557 has its CatchHandler @ 004c768c */
              lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
            }
            else {
                    /* try { // try from 004c755c to 004c7577 has its CatchHandler @ 004c76d4 */
              FUN_004ca4f4(acStack_88);
              lift_string_lift_string
                        ((lift_string
                          *)((ulong *)((char *)frame_b0 + 0x0)),acStack_88);
              uVar1 = (*((ulong *)((char *)frame_b0 + 0x0))) >> 1 & 0x7f;
              pcVar2 = (char *)((ulong)((ulong *)((char *)frame_b0 + 0x0)) | 1);
              if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
                uVar1 = (*((ulong *)((char *)frame_b0 + 0x8)));
                pcVar2 = (*((char **)((char *)frame_b0 + 0x10)));
              }
                    /* try { // try from 004c7594 to 004c759b has its CatchHandler @ 004c7688 */
              lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
            }
            if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
              lift_delete((*((char **)((char *)frame_b0 + 0x10))));
            }
            pcVar2 = (char *)((ulong)((lift_string *)frame_d8) | 1);
            if (((byte)((unsigned char *)frame_d8)[0] & 1) != 0) {
              pcVar2 = (*((char **)((char *)frame_d8 + 0x10)));
            }
                    /* try { // try from 004c75bc to 004c7623 has its CatchHandler @ 004c76f8 */
            CSprSSBP_StInfoSSAE_AddAnime(pSVar9,pcVar2,0);
            CSprSSBP_StInfoSSAE_ChangeAnime(pSVar9,0,false);
            CSprSSBP_StInfoSSAE_SetPos(pSVar9,548.0,130.0);
            (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
            (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
            uStack_98 = 0;
            (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
            puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
            if ((void *)puVar10 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
              puVar11 = (undefined8 *)(puVar10 + 4);
              puVar10[1] = (undefined8)(0);
              *puVar10 = (undefined8)(0);
              puVar10[3] = (undefined8)(0);
              puVar10[2] = (undefined8)(0);
              *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar11;
            }
            else {
              lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                          *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
              puVar11 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
            }
            puVar11[-4] = (undefined8)(pSVar9);
            *(undefined4 *)(puVar11 + -2) = 0;
            *(undefined2 *)((long)puVar11 + -0xc) = 0x101;
            puVar11[-3] = (undefined8)(0xffffffff);
          }
          if (((byte)((unsigned char *)frame_d8)[0] & 1) != 0) {
            lift_delete((*((char **)((char *)frame_d8 + 0x10))));
          }
        }
      }
    }
  }
  if (*(long *)(lVar3 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createAtomWin(0x3c6e28UL, (void *)static_cast<void (*)(CommonDialog *, int, int, char *, char *, char *, char *, char *, char *, char *, char *, char *, int, int, int, int)>(&CommonDialog_createAtomWin));
