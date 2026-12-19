#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x428750

/* CMenuNewGame_Action() */

void __thiscall CMenuNewGame_Action(CMenuNewGame *self)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  ulong uVar4;
  undefined8 *puVar5;
  CVPDataBase *pCVar6;
  CMenuManager *pCVar7;
  CSSBPManager *pCVar8;
  CommonDialog *pCVar9;
  
  uVar4 = (decltype(uVar4))CMenuBase_basicAction((CMenuBase *)self);
  if ((((uVar4 & 1) != 0) && (*(float *)(((unsigned char *)self) + 0x50) <= 0.0)) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) {
    CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
  }
  if (((unsigned char *)self)[0xb8] != (unsigned char)0x0) {
    return;
  }
  if (*(CommonDialog **)(((unsigned char *)self) + 0xa8) != (CommonDialog *)0x0) {
    iVar3 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0xa8));
    if (iVar3 == 0) {
      CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0xa8),10);
      *(undefined4 *)(((unsigned char *)self) + 0xb0) = 0;
      return;
    }
    if (iVar3 == 1) {
      CommonDialog_close((CommonDialog *)*(CommonDialogWindowBase **)(((unsigned char *)self) + 0xa8),10);
      *(undefined4 *)(((unsigned char *)self) + 0xb0) = 1;
      return;
    }
    uVar4 = (decltype(uVar4))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0xa8));
    if ((uVar4 & 1) != 0) {
      if (*(int *)(((unsigned char *)self) + 0xb0) == 0) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x1;
        puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
        pCVar6 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
        if (pCVar6 == (CVPDataBase *)0x0) {
          pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00428840 to 00428843 has its CatchHandler @ 00428bd0 */
          CVPDataBase_CVPDataBase(pCVar6);
          *(CVPDataBase **)puVar1 = pCVar6;
        }
        CVPDataBase_setGameModeForOpening(pCVar6,*(int *)(((unsigned char *)self) + 0xb4));
        pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
        if (pCVar6 == (CVPDataBase *)0x0) {
          pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00428868 to 0042886b has its CatchHandler @ 00428bcc */
          CVPDataBase_CVPDataBase(pCVar6);
          *(CVPDataBase **)puVar1 = pCVar6;
        }
        CVPDataBase_setOpeningSkipFlag(pCVar6,true);
        /* NOTE: hand-fixed: undeclared free functions, called by vaddr. */
        lift_fcall(0x2dff94UL);
        lift_fcall(0x2dff88UL, 0U);
        if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3b70, 0, 8) & 1) == 0) && /* NOTE: hand-fixed guard read */
           (iVar3 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc59b8, 0, 8),
           iVar3 != 0)) {
          memset((*(unsigned char **)&PTR_singleton_00bc59b8) + 8,0,0x420);
          lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar2,&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
        }
        /* NOTE: hand-fixed: not lifted yet; call by vaddr */
        lift_fcall(0x30152cUL, lift_load(&PTR_singleton_00bc59b8, 0, 8), "CgkI6M2Vg8gcEAIQLA");
        puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
        pCVar7 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
        if (pCVar7 == (CMenuManager *)0x0) {
          pCVar7 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 004288c8 to 004288cb has its CatchHandler @ 00428bc8 */
          CMenuManager_CMenuManager(pCVar7);
          *(CMenuManager **)puVar2 = pCVar7;
        }
        CMenuManager_SetNextMainMenu(pCVar7,2);
        if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
          *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
        pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
        if (pCVar6 == (CVPDataBase *)0x0) {
          pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042890c to 0042890f has its CatchHandler @ 00428bc4 */
          CVPDataBase_CVPDataBase(pCVar6);
          *(CVPDataBase **)puVar1 = pCVar6;
        }
        CVPDataBase_setIsEndTitleEndFlag(pCVar6,true);
        LiteDrawScreenFill_init(0x30000010,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 8));
      }
      puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
      pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar8 == (CSSBPManager *)0x0) {
        pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00428954 to 00428957 has its CatchHandler @ 00428bd4 */
        CSSBPManager_CSSBPManager(pCVar8);
        *(CSSBPManager **)puVar1 = pCVar8;
      }
      ((unsigned char *)pCVar8)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
      pCVar9 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0xa8));
      if (pCVar9 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar9);
        lift_delete(pCVar9);
      }
      *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
      return;
    }
LAB_00428ab0:
    puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
    pCVar7 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
    if (pCVar7 == (CMenuManager *)0x0) {
      pCVar7 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00428acc to 00428acf has its CatchHandler @ 00428bd8 */
      CMenuManager_CMenuManager(pCVar7);
      *(CMenuManager **)puVar1 = pCVar7;
    }
    *(undefined4 *)(((unsigned char *)pCVar7) + 0x30) = *(undefined4 *)(((unsigned char *)self) + 0xb4);
    return;
  }
  uVar4 = (decltype(uVar4))CSprSSBP_StInfoSSAE_IsTrigger(*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
  if ((uVar4 & 1) != 0) {
    CMenuManager_SoundPlay(2);
    *(undefined4 *)(((unsigned char *)self) + 0xb4) = 0;
LAB_004289dc:
    CMenuNewGame_updateScreen(self);
    return;
  }
  uVar4 = (decltype(uVar4))CSprSSBP_StInfoSSAE_IsTrigger(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
  if ((uVar4 & 1) != 0) {
    CMenuManager_SoundPlay(2);
    *(undefined4 *)(((unsigned char *)self) + 0xb4) = 1;
    goto LAB_004289dc;
  }
  uVar4 = (decltype(uVar4))CSprSSBP_StInfoSSAE_IsTrigger(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
  if ((uVar4 & 1) != 0) {
    CMenuManager_SoundPlay(2);
    *(undefined4 *)(((unsigned char *)self) + 0xb4) = 2;
    goto LAB_004289dc;
  }
  uVar4 = (decltype(uVar4))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  if (((uVar4 & 1) != 0) || (uVar4 = (decltype(uVar4))CMenuManager_IsButtonCancel(), (uVar4 & 1) != 0)) {
    CMenuManager_SoundPlay(1);
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    return;
  }
  uVar4 = (decltype(uVar4))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  if ((uVar4 & 1) == 0) goto LAB_00428ab0;
  CMenuManager_SoundPlay(0);
  pCVar9 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00428a58 to 00428a87 has its CatchHandler @ 00428bc0 */
  CommonDialog_CommonDialog(pCVar9,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,11000,false,
             (CommonDialogTextDispBase *)0x0,0);
  iVar3 = *(int *)(((unsigned char *)self) + 0xb4);
  *(CommonDialog **)(((unsigned char *)self) + 0xa8) = pCVar9;
  if (iVar3 == 0) {
    puVar5 = (undefined8 *)lift_load(&PTR_NewGameDialog1_00bc0158, 0, 8);
  }
  else if (iVar3 == 1) {
    puVar5 = (undefined8 *)lift_load(&PTR_NewGameDialog2_00bc0db0, 0, 8);
  }
  else {
    if (iVar3 != 2) goto LAB_00428b08;
    puVar5 = (undefined8 *)lift_load(&PTR_NewGameDialog3_00bc1998, 0, 8);
  }
  CommonDialog_createLittleLine1YesNoButtonNoYesSound(pCVar9,(char *)*puVar5,0,1);
LAB_00428b08:
  CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0xa8),10);
  *(undefined4 *)(((unsigned char *)self) + 0xb0) = 0xffffffff;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00428b38 to 00428b3b has its CatchHandler @ 00428bbc */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar1 = pCVar8;
  }
  ((unsigned char *)pCVar8)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
  return;
}


static lift_fn_register lift_reg_CMenuNewGame_Action(0x328750UL, (void *)static_cast<void (*)(CMenuNewGame *)>(&CMenuNewGame_Action));
