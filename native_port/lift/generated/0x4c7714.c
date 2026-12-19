#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_004ca4f4(...);
// createMpConvertWin @ 0x4c7714

/* CommonDialog_createMpConvertWin(int, char const*, char const*, char const*, char const*, int,
   int, int, int) */

void __thiscall
CommonDialog_createMpConvertWin(CommonDialog *self,int param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          int param_6,int param_7,int param_8,int param_9)

{
  ulong uVar1;
  char *pcVar2;
  long lVar3;
  undefined8 uVar4;
  undefined *puVar5;
  int iVar6;
  CSprSSBP *pCVar7;
  StInfoSSAE *pSVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  CSSBPManager *pCVar11;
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
  uVar4 = (decltype(uVar4))lift_load(&DAT_009e86b0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar4;
  if (489.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_c0 = (StInfoSSAE *)0x0;
  uStack_b8 = 0xffffffff;
  pCVar11 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar11 == (CSSBPManager *)0x0) {
    pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c77e0 to 004c77e3 has its CatchHandler @ 004c7da4 */
    CSSBPManager_CSSBPManager(pCVar11);
    *(CSSBPManager **)puVar5 = pCVar11;
  }
  pCVar7 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,5);
  pSVar8 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar7,"dlg_l_06_mp",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_c0 = (StInfoSSAE *)(pSVar8);
  if (pSVar8 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar8,"06_mp",0);
    iVar6 = (int)(intptr_t)pSVar8;
    CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x0,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x1,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x2,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x3,param_5);
    uStack_b8 = 100;
    CSprSSBP_StInfoSSAE_SetPos(pSVar8,640.0,360.0);
    puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar9 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_c0);
    }
    else {
      puVar9[1] = (undefined8)(CONCAT44(uStack_b4,uStack_b8));
      *puVar9 = (undefined8)(local_c0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar9 + 2;
    }
    CommonDialog_addCustomYesButton(self,param_6,770.0,548.0);
    CommonDialog_addCustomNoButton(self,param_7,510.0,548.0);
    CommonDialog_addCustomCnaselButton(self,param_7,1030.0,150.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_7;
    pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
    if (pCVar11 == (CSSBPManager *)0x0) {
      pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c7930 to 004c7933 has its CatchHandler @ 004c7d98 */
      CSSBPManager_CSSBPManager(pCVar11);
      *(CSSBPManager **)puVar5 = pCVar11;
    }
    pCVar7 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,5);
    pSVar8 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar7,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar8 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar8,"01_l_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar8,"02_l_tap",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar8,1,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar8,0,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar8,-0x20,-0x2a,0x20,0x2a);
      CSprSSBP_StInfoSSAE_SetPos(pSVar8,492.0,282.0);
      (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
      (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
      uStack_98 = 0;
      (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
      puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar9 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar10 = (undefined8 *)(puVar9 + 4);
        puVar9[1] = (undefined8)(0);
        *puVar9 = (undefined8)(0);
        puVar9[3] = (undefined8)(0);
        puVar9[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar10;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
        puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      uVar4 = (decltype(uVar4))lift_load(&DAT_009cada0, 0, 8);
      puVar10[-4] = (undefined8)(pSVar8);
      *(undefined2 *)((long)puVar10 + -0xc) = 0x101;
      *(undefined8 *)((long)puVar10 + -0x14) = uVar4;
      *(int *)(puVar10 + -3) = param_9;
      pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
      if (pCVar11 == (CSSBPManager *)0x0) {
        pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c7a48 to 004c7a4b has its CatchHandler @ 004c7d8c */
        CSSBPManager_CSSBPManager(pCVar11);
        *(CSSBPManager **)puVar5 = pCVar11;
      }
      pCVar7 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,5);
      pSVar8 = (StInfoSSAE *)
               CSprSSBP_CreateSSAE(pCVar7,"dlg_btn_arw",*(int *)(((unsigned char *)self) + 0x2e4) + 0x14,
                          *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (pSVar8 != (StInfoSSAE *)0x0) {
        CSprSSBP_StInfoSSAE_AddAnime(pSVar8,"03_r_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar8,"04_r_tap",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar8,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar8,0,false);
        CSprSSBP_StInfoSSAE_BindTouch(pSVar8,-0x20,-0x2a,0x20,0x2a);
        CSprSSBP_StInfoSSAE_SetPos(pSVar8,789.0,282.0);
        (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
        (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
        uStack_98 = 0;
        (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
        puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        if ((void *)puVar9 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
          puVar10 = (undefined8 *)(puVar9 + 4);
          puVar9[1] = (undefined8)(0);
          *puVar9 = (undefined8)(0);
          puVar9[3] = (undefined8)(0);
          puVar9[2] = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar10;
        }
        else {
          lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                      *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
          puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
        }
        puVar10[-4] = (undefined8)(pSVar8);
        *(undefined8 *)((long)puVar10 + -0x14) = uVar4;
        *(undefined2 *)((long)puVar10 + -0xc) = 0x101;
        *(int *)(puVar10 + -3) = param_8;
        pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
        if (pCVar11 == (CSSBPManager *)0x0) {
          pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c7b5c to 004c7b5f has its CatchHandler @ 004c7d88 */
          CSSBPManager_CSSBPManager(pCVar11);
          *(CSSBPManager **)puVar5 = pCVar11;
        }
        pCVar7 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,5);
        pSVar8 = (StInfoSSAE *)
                 CSprSSBP_CreateSSAE(pCVar7,"dlg_icon_item",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                            *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
        if (pSVar8 != (StInfoSSAE *)0x0) {
          lift_string_lift_string(((lift_string *)frame_d8),"");
          if ((byte)(*(unsigned char **)&PTR_ItemInitData_00bc3af0)[(long)param_1 * 0x20 + -1] < 10) {
                    /* try { // try from 004c7bc4 to 004c7bd7 has its CatchHandler @ 004c7db0 */
            lift_string_append(((lift_string *)frame_d8),"0",1);
                    /* try { // try from 004c7bd8 to 004c7bf3 has its CatchHandler @ 004c7d94 */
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
                    /* try { // try from 004c7c10 to 004c7c17 has its CatchHandler @ 004c7d58 */
            lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
          }
          else {
                    /* try { // try from 004c7c1c to 004c7c37 has its CatchHandler @ 004c7d90 */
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
                    /* try { // try from 004c7c54 to 004c7c5b has its CatchHandler @ 004c7d54 */
            lift_string_append(((lift_string *)frame_d8),pcVar2,uVar1);
          }
          if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
            lift_delete((*((char **)((char *)frame_b0 + 0x10))));
          }
          pcVar2 = (char *)((ulong)((lift_string *)frame_d8) | 1);
          if (((byte)((unsigned char *)frame_d8)[0] & 1) != 0) {
            pcVar2 = (*((char **)((char *)frame_d8 + 0x10)));
          }
                    /* try { // try from 004c7c84 to 004c7cef has its CatchHandler @ 004c7db0 */
          CSprSSBP_StInfoSSAE_AddAnime(pSVar8,pcVar2,0);
          CSprSSBP_StInfoSSAE_ChangeAnime(pSVar8,0,false);
          CSprSSBP_StInfoSSAE_SetPos(pSVar8,569.0,160.0);
          (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
          (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
          uStack_98 = 0;
          (*((char **)((char *)frame_b0 + 0x10))) = (char *)0x0;
          puVar9 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          if ((void *)puVar9 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
            puVar10 = (undefined8 *)(puVar9 + 4);
            puVar9[1] = (undefined8)(0);
            *puVar9 = (undefined8)(0);
            puVar9[3] = (undefined8)(0);
            puVar9[2] = (undefined8)(0);
            *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar10;
          }
          else {
            lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                        *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_b0 + 0x0)));
            puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
          }
          puVar10[-4] = (undefined8)(pSVar8);
          *(undefined4 *)(puVar10 + -2) = 0;
          *(undefined2 *)((long)puVar10 + -0xc) = 0x101;
          puVar10[-3] = (undefined8)(0xffffffff);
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


static lift_fn_register lift_reg_CommonDialog_createMpConvertWin(0x3c7714UL, (void *)static_cast<void (*)(CommonDialog *, int, char *, char *, char *, char *, int, int, int, int)>(&CommonDialog_createMpConvertWin));
