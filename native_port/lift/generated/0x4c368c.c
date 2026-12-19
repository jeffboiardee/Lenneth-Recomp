#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createItemExBattle @ 0x4c368c

/* CommonDialog_createItemExBattle(char const*, char const*, char const*, char const*, char const*,
   int, int) */

void __thiscall
CommonDialog_createItemExBattle(CommonDialog *self,char *param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          int param_6,int param_7)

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
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e86a8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (416.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_a0 = (StInfoSSAE *)0x0;
  uStack_98 = 0xffffffff;
  pCVar9 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar9 == (CSSBPManager *)0x0) {
    pCVar9 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c3750 to 004c3753 has its CatchHandler @ 004c39e8 */
    CSSBPManager_CSSBPManager(pCVar9);
    *(CSSBPManager **)puVar3 = pCVar9;
  }
  pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar9,5);
  pSVar6 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar5,"dlg_long",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                      *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_a0 = (StInfoSSAE *)(pSVar6);
  if (pSVar6 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"03_item",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xa18),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xa68),7);
    iVar4 = (int)(intptr_t)pSVar6;
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x4,param_1);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x5,param_2);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xab8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xb08),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)pSVar6) + 0xb58),7);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x6,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x7,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x8,param_5);
    CSprSSBP_StInfoSSAE_SetPos(pSVar6,640.0,300.0);
    puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_a0);
    }
    else {
      puVar7[1] = (undefined8)(CONCAT44(uStack_94,uStack_98));
      *puVar7 = (undefined8)(local_a0);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar7 + 2;
    }
    CommonDialog_addCustomCnaselButton(self,param_6,1032.0,206.0);
    pCVar9 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
    if (pCVar9 == (CSSBPManager *)0x0) {
      pCVar9 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c38a0 to 004c38a3 has its CatchHandler @ 004c39dc */
      CSSBPManager_CSSBPManager(pCVar9);
      *(CSSBPManager **)puVar3 = pCVar9;
    }
    pCVar5 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar9,3);
    pSVar6 = (StInfoSSAE *)
             CSprSSBP_CreateSSAE(pCVar5,"btl_cmd_btn_use",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                        *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (pSVar6 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar6,"02_tap",0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar6,1,false);
      CSprSSBP_StInfoSSAE_BindTouch(pSVar6,-0x80,-0x3a,0x80,0x3a);
      CSprSSBP_StInfoSSAE_SetPos(pSVar6,*(float *)(((unsigned char *)self) + 0x20),*(float *)(((unsigned char *)self) + 0x24) + 120.0 + -48.0 + 60.0);
      uStack_88 = 0;
      local_90 = 0;
      uStack_78 = 0;
      uStack_80 = 0;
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
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_90);
        puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      puVar8[-4] = (undefined8)(pSVar6);
      *(undefined8 *)((long)puVar8 + -0x14) = 0;
      *(int *)(puVar8 + -3) = param_7;
      *(undefined2 *)((long)puVar8 + -0xc) = 0x101;
      *(int *)(((unsigned char *)self) + 0x254) = param_6;
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createItemExBattle(0x3c368cUL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, char *, char *, int, int)>(&CommonDialog_createItemExBattle));
