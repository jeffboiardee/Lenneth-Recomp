#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x42cd14

/* CMenuOption_update() */

void __thiscall CMenuOption_update(CMenuOption *self)

{
  char *pcVar1;
  char *pcVar2;
  long lVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  uint uVar7;
  long *plVar8;
  CommonDialog *pCVar9;
  CMenuOptionEnv *this_00;
  ulong uVar10;
  FrameWallNode *this_01;
  StSaveData *this_02;
  bool bVar11;
  CVPDataBase *pCVar12;
  CSSBPManager *pCVar13;
  byte local_50 [16];
  void *local_40;
  long local_38;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8);
  lVar3 = tpidr_el0;
  local_38 = *(long *)(lVar3 + 0x28);
  if (((unsigned char *)self)[0x194] != (unsigned char)0x0) {
    if (*(int *)(((unsigned char *)self) + 0x198) < 0xff) {
      LiteDraw_begin((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8));
      uVar7 = 0xff;
      if ((int)(*(int *)(((unsigned char *)self) + 0x198) + 5U) < 0xfe) {
        uVar7 = *(int *)(((unsigned char *)self) + 0x198) + 5U;
      }
      *(uint *)(((unsigned char *)self) + 0x198) = uVar7;
      LiteDraw_drawFill((LiteDraw *)puVar4,uVar7);
    }
    else {
      pCVar12 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar12 == (CVPDataBase *)0x0) {
        pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042cdf4 to 0042cdf7 has its CatchHandler @ 0042d598 */
        CVPDataBase_CVPDataBase(pCVar12);
        *(CVPDataBase **)puVar5 = pCVar12;
      }
      CVPDataBase_setIsMuteSe(pCVar12,true);
      pCVar12 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
      if (pCVar12 == (CVPDataBase *)0x0) {
        pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042ce1c to 0042ce1f has its CatchHandler @ 0042d594 */
        CVPDataBase_CVPDataBase(pCVar12);
        *(CVPDataBase **)puVar5 = pCVar12;
      }
      CVPDataBase_setGoTitleInCampFlag(pCVar12,true);
      if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    }
    goto LAB_0042cfb8;
  }
  if (*(long **)(((unsigned char *)self) + 0x160) == (long *)0x0) {
    if (*(long **)(((unsigned char *)self) + 0x170) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x170) + 0x18), *(long **)(((unsigned char *)self) + 0x170));
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x170));
      if (*(char *)((long)plVar8 + 0x4c) == '\0') {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
      }
      if ((*(float *)(plVar8 + 10) < 1.0) || (*(int *)((long)plVar8 + 0x5c) < 3)) goto LAB_0042cfb8;
      lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
      *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
      goto LAB_0042cfac;
    }
    if (*(long **)(((unsigned char *)self) + 0x168) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x168) + 0x18), *(long **)(((unsigned char *)self) + 0x168));
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x168));
      if (*(char *)((long)plVar8 + 0x4c) == '\0') {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
      }
      if ((*(float *)(plVar8 + 10) < 1.0) || (*(int *)((long)plVar8 + 0x5c) < 3)) goto LAB_0042cfb8;
      lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
      *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
      goto LAB_0042cfac;
    }
    if (*(long **)(((unsigned char *)self) + 0x180) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x180) + 0x18), *(long **)(((unsigned char *)self) + 0x180));
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x180));
      if (*(char *)((long)plVar8 + 0x4c) == '\0') {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
      }
      if ((*(float *)(plVar8 + 10) < 1.0) || (*(int *)((long)plVar8 + 0x5c) < 3)) goto LAB_0042cfb8;
      lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
      *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
      goto LAB_0042cfac;
    }
    if (*(long **)(((unsigned char *)self) + 0x178) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x178) + 0x18), *(long **)(((unsigned char *)self) + 0x178));
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x178));
      if (*(char *)((long)plVar8 + 0x4c) == '\0') {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
      }
      if ((*(float *)(plVar8 + 10) < 1.0) || (*(int *)((long)plVar8 + 0x5c) < 3)) goto LAB_0042cfb8;
      lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
      *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
      goto LAB_0042cfac;
    }
    pCVar9 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x150));
    if (pCVar9 != (CommonDialog *)0x0) {
      iVar6 = *(int *)(((unsigned char *)self) + 0x158);
      if (iVar6 == 2) {
        uVar7 = (decltype(uVar7))CommonDialog_update(pCVar9);
        if (uVar7 < 2) {
LAB_0042d1e4:
          *(undefined4 *)(((unsigned char *)self) + 0x54) = 1;
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x150),10);
        }
      }
      else if (iVar6 == 1) {
        iVar6 = CommonDialog_update(pCVar9);
        if (iVar6 == 1) goto LAB_0042d1e4;
        if (iVar6 == 0) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x150),10);
          *(undefined4 *)(((unsigned char *)self) + 0x54) = 0;
        }
      }
      else if (iVar6 == 0) {
        iVar6 = CommonDialog_update(pCVar9);
        if (iVar6 == 1) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x150),10);
          *(undefined4 *)(((unsigned char *)self) + 0x54) = 1;
          puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
          pCVar13 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
          if (pCVar13 == (CSSBPManager *)0x0) {
            pCVar13 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042d2f4 to 0042d2f7 has its CatchHandler @ 0042d564 */
            CSSBPManager_CSSBPManager(pCVar13);
            *(CSSBPManager **)puVar4 = pCVar13;
          }
          ((unsigned char *)pCVar13)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
        }
        else if (iVar6 == 0) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x150),10);
          *(undefined4 *)(((unsigned char *)self) + 0x54) = 0xffffffff;
        }
      }
      uVar10 = (decltype(uVar10))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0x150));
      if ((uVar10 & 1) == 0) goto LAB_0042cfb8;
      pCVar9 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x150));
      if (pCVar9 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar9);
        lift_delete(pCVar9);
      }
      iVar6 = *(int *)(((unsigned char *)self) + 0x54);
      *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
      puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      if (iVar6 != 1) {
        if (iVar6 != 0) {
          if (iVar6 == -1) {
            CMenuOption_controlEnable(self,false);
            lift_fcall(0x3a9590UL,(void *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8),0x20000,(void *)0,true);
            *(unsigned char *)((char *)((unsigned char *)self) + 0x194) = 0x1;
            this_01 = (FrameWallNode *)FrameWallNode_getInstance();
            FrameWallNode_setMapName(this_01,-1);
            *(undefined4 *)(((unsigned char *)self) + 0x198) = 0;
            puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
            if (*(long *)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8) == 0) {
              this_02 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 0042d3b8 to 0042d3bb has its CatchHandler @ 0042d56c */
              CVPSystemData_StSaveData_StSaveData(this_02);
              *(StSaveData **)puVar4 = this_02;
            }
            CVPSystemData_Save();
          }
          goto LAB_0042cfb8;
        }
        if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
          pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042d3e8 to 0042d3eb has its CatchHandler @ 0042d568 */
          CVPDataBase_CVPDataBase(pCVar12);
          *(CVPDataBase **)puVar4 = pCVar12;
        }
        CVPDataBase_LaunchBook();
      }
      goto LAB_0042cfac;
    }
    if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x148) != (StInfoSSAE *)0x0) &&
       (uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x148)), (uVar10 & 1) != 0)
       ) {
      CMenuManager_SoundPlay(0);
      *(undefined4 *)(((unsigned char *)self) + 0x158) = 0;
      pCVar9 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0042d058 to 0042d087 has its CatchHandler @ 0042d58c */
      CommonDialog_CommonDialog(pCVar9,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      pcVar1 = (char *)(*(char **)lift_load(&PTR_StrCMenuOptionBack_00bc4790, 0, 8));
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_StrCMenuOptionBack_00bc4790) + 8));
      *(CommonDialog **)(((unsigned char *)self) + 0x150) = pCVar9;
      CommonDialog_createLittleLine2YesNoButton(pCVar9,pcVar1,pcVar2,0,1);
      CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x150),10);
      pCVar13 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar13 == (CSSBPManager *)0x0) {
        pCVar13 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042d0d4 to 0042d0d7 has its CatchHandler @ 0042d588 */
        CSSBPManager_CSSBPManager(pCVar13);
        *(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8) = pCVar13;
      }
      ((unsigned char *)pCVar13)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
      goto LAB_0042cfb8;
    }
    CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0));
    uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8));
    if ((uVar10 & 1) != 0) {
      CMenuManager_SoundPlay(0);
      this_00 = (CMenuOptionEnv *)(lift_new(0x2e8));
                    /* try { // try from 0042d134 to 0042d137 has its CatchHandler @ 0042d590 */
      CMenuOptionEnv_CMenuOptionEnv(this_00);
      *(CMenuOptionEnv **)(((unsigned char *)self) + 0x160) = this_00;
      goto LAB_0042d13c;
    }
    uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x100));
    if ((uVar10 & 1) == 0) {
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x108));
      if ((uVar10 & 1) != 0) {
        CMenuManager_SoundPlay(0);
        if (((PTR_singleton_00bc3b70 & 1) == 0) &&
           (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc59b8, 0, 8),
           iVar6 != 0)) {
          memset((*(unsigned char **)&PTR_singleton_00bc59b8) + 8,0,0x420);
          lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar4,&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
        }
        fine_lib_Lib_GameCenterManager_ShowAchievementList();
        uVar10 = (decltype(uVar10))CMenuManager_IsButtonCancel();
        goto joined_r0x0042d2bc;
      }
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x110));
      if ((uVar10 & 1) != 0) {
        CMenuManager_SoundPlay(0);
        this_00 = (CMenuOptionEnv *)(lift_new(0x268));
                    /* try { // try from 0042d434 to 0042d437 has its CatchHandler @ 0042d560 */
        CMenuDLC_CMenuDLC((CMenuDLC *)this_00);
        *(CMenuOptionEnv **)(((unsigned char *)self) + 0x180) = this_00;
LAB_0042d13c:
        *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
        if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
          *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
        }
        ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x0;
        CMenuOption_controlEnable(self,false);
LAB_0042d174:
        uVar10 = (decltype(uVar10))CMenuManager_IsButtonCancel();
        goto joined_r0x0042d2bc;
      }
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x118));
      if ((uVar10 & 1) != 0) {
        CMenuManager_SoundPlay(0);
        this_00 = (CMenuOptionEnv *)(lift_new(0xd8));
                    /* try { // try from 0042d460 to 0042d463 has its CatchHandler @ 0042d550 */
        CMenuOptionHelp_CMenuOptionHelp((CMenuOptionHelp *)this_00);
        *(CMenuOptionEnv **)(((unsigned char *)self) + 0x168) = this_00;
        goto LAB_0042d13c;
      }
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x120));
      if ((uVar10 & 1) != 0) {
        CMenuManager_SoundPlay(0);
        puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
        pCVar12 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
        if (pCVar12 == (CVPDataBase *)0x0) {
          pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042d49c to 0042d49f has its CatchHandler @ 0042d548 */
          CVPDataBase_CVPDataBase(pCVar12);
          *(CVPDataBase **)puVar4 = pCVar12;
        }
        CVPDataBase_setBackGroundVisible(pCVar12,false);
        this_00 = (CMenuOptionEnv *)(lift_new(0xf0));
                    /* try { // try from 0042d4bc to 0042d4bf has its CatchHandler @ 0042d54c */
        CMenuOptionLicense_CMenuOptionLicense((CMenuOptionLicense *)this_00);
        *(CMenuOptionEnv **)(((unsigned char *)self) + 0x178) = this_00;
        goto LAB_0042d13c;
      }
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x128));
      if ((uVar10 & 1) != 0) goto LAB_0042d174;
      CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x130));
      CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x138));
      uVar10 = (decltype(uVar10))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x140));
      if ((uVar10 & 1) == 0) goto LAB_0042d174;
    }
    else {
      iVar6 = *(int *)(((unsigned char *)self) + 0x188);
      CMenuManager_SoundPlay(0);
      if (iVar6 != 1) {
        this_00 = (CMenuOptionEnv *)(lift_new(0xf0));
                    /* try { // try from 0042d408 to 0042d40b has its CatchHandler @ 0042d570 */
        CMenuCloud_CMenuCloud((CMenuCloud *)this_00);
        *(CMenuOptionEnv **)(((unsigned char *)self) + 0x170) = this_00;
        goto LAB_0042d13c;
      }
      plVar8 = (long *)cocos2d_Application_getInstance();
      puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
      pCVar12 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar12 == (CVPDataBase *)0x0) {
        pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042d23c to 0042d243 has its CatchHandler @ 0042d554 */
        CVPDataBase_CVPDataBase(pCVar12);
        *(CVPDataBase **)puVar4 = pCVar12;
      }
      CVPDataBase_getBookStoreURL(pCVar12);
                    /* try { // try from 0042d260 to 0042d26b has its CatchHandler @ 0042d574 */
      lift_icall((void *)(*plVar8 + 0x58), plVar8,local_50);
      if ((local_50[0] & 1) == 0) goto LAB_0042d174;
      lift_delete(local_40);
      uVar10 = (decltype(uVar10))CMenuManager_IsButtonCancel();
joined_r0x0042d2bc:
      if ((uVar10 & 1) == 0) goto LAB_0042cfb8;
    }
    CMenuManager_SoundPlay(1);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x0;
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    bVar11 = false;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
  }
  else {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x160) + 0x18), *(long **)(((unsigned char *)self) + 0x160));
    plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x160));
    if (*(char *)((long)plVar8 + 0x4c) == '\0') {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
    }
    if ((*(float *)(plVar8 + 10) < 1.0) || (*(int *)((long)plVar8 + 0x5c) < 3)) goto LAB_0042cfb8;
    lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
    *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
LAB_0042cfac:
    bVar11 = true;
  }
  CMenuOption_controlEnable(self,bVar11);
LAB_0042cfb8:
  if (*(long *)(lVar3 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOption_update(0x32cd14UL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_update));
