#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// control @ 0x4407e0

/* CMenuTitle_control() */

void __thiscall CMenuTitle_control(CMenuTitle *self)

{
  int iVar1;
  undefined *puVar2;
  ulong uVar3;
  CommonDialog *this_00;
  CMenuDLCTop *this_01;
  CMenuLibrary *this_02;
  CMenuOption *this_03;
  long lVar4;
  CSSBPManager *this_04;
  CVPDataBase *pCVar5;
  CMenuContinue *this_05;
  CMenuManager *pCVar6;
  CMenuNewGame *this_06;
  CMenuCera *this_07;
  
  if (0.0 < *(float *)(((unsigned char *)self) + 0x50)) {
    CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
    return;
  }
  iVar1 = *(int *)(((unsigned char *)self) + 0x5c);
  uVar3 = (decltype(uVar3))CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
  if (iVar1 < 3) {
    return;
  }
  if ((uVar3 & 1) == 0) {
    return;
  }
  if ((((unsigned char *)self)[0x180] != (unsigned char)0x0) && (uVar3 = (decltype(uVar3))CCursor_IsBackButton(), (uVar3 & 1) != 0)) {
    this_00 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0044085c to 0044088f has its CatchHandler @ 00440e18 */
    CommonDialog_CommonDialog(this_00,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10),640.0,360.0,600.0,400.0,
               0x70000000,false,(CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)(((unsigned char *)self) + 0xb8) = this_00;
    CommonDialog_createLittleLine1YesNoButton(this_00,"Close the app?",1,2);
    CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0xb8),10);
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    this_04 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_04 == (CSSBPManager *)0x0) {
      this_04 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004408d8 to 004408db has its CatchHandler @ 00440e10 */
      CSSBPManager_CSSBPManager(this_04);
      *(CSSBPManager **)puVar2 = this_04;
    }
    ((unsigned char *)this_04)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
    return;
  }
  if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x140) == (StInfoSSAE *)0x0) ||
     (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x140)),
     puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8), (uVar3 & 1) == 0)) {
    if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x120) == (StInfoSSAE *)0x0) ||
       (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x120)), (uVar3 & 1) == 0))
    {
      if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x130) == (StInfoSSAE *)0x0) ||
         (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x130)), (uVar3 & 1) == 0)
         ) {
        if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x128) != (StInfoSSAE *)0x0) &&
           (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x128)),
           (uVar3 & 1) != 0)) {
          if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
            *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
            CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
          }
          CMenuManager_SoundPlay(0);
          this_03 = (CMenuOption *)(lift_new(0x1a0));
                    /* try { // try from 00440abc to 00440abf has its CatchHandler @ 00440dfc */
          CMenuOption_CMenuOption(this_03);
          *(CMenuOption **)(((unsigned char *)self) + 0x88) = this_03;
          CMenuOption_InitTitle(this_03);
          CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(*(long *)(((unsigned char *)self) + 0x88) + 8));
          lVar4 = *(long *)(((unsigned char *)self) + 0x88);
          *(undefined4 *)(lVar4 + 0x54) = 0;
          if (*(float *)(lVar4 + 0x50) == 1.0) {
            *(undefined4 *)(lVar4 + 0x50) = 0x3f666666;
          }
          *(undefined1 *)(lVar4 + 0x4c) = 1;
          puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
          pCVar6 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
          if (pCVar6 == (CMenuManager *)0x0) {
            pCVar6 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00440b24 to 00440b27 has its CatchHandler @ 00440df8 */
            CMenuManager_CMenuManager(pCVar6);
            *(CMenuManager **)puVar2 = pCVar6;
          }
          CMenuManager_SetNextMainMenu(pCVar6,4);
          CMenuTitle_enableControl(self,false);
          *(unsigned char *)((char *)((unsigned char *)self) + 0x162) = 0x1;
          goto LAB_00440c14;
        }
        if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x138) == (StInfoSSAE *)0x0) ||
           (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x138)),
           puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8), (uVar3 & 1) == 0)) {
          if ((*(StInfoSSAE **)(((unsigned char *)self) + 0x118) != (StInfoSSAE *)0x0) &&
             (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x118)),
             (uVar3 & 1) != 0)) {
            if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
              *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
              CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
            }
            CMenuManager_SoundPlay(0);
            puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
            pCVar6 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
            if (pCVar6 == (CMenuManager *)0x0) {
              pCVar6 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00440c7c to 00440c7f has its CatchHandler @ 00440dec */
              CMenuManager_CMenuManager(pCVar6);
              *(CMenuManager **)puVar2 = pCVar6;
            }
            CMenuManager_SetNextMainMenu(pCVar6,6);
            CMenuTitle_enableControl(self,false);
            puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
            pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
            if (pCVar5 == (CVPDataBase *)0x0) {
              pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440cb8 to 00440cbb has its CatchHandler @ 00440de8 */
              CVPDataBase_CVPDataBase(pCVar5);
              *(CVPDataBase **)puVar2 = pCVar5;
            }
            CVPDataBase_setPrologFlag(pCVar5,true);
            return;
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x150) == (StInfoSSAE *)0x0) {
            return;
          }
          uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x150));
          if ((uVar3 & 1) == 0) {
            return;
          }
          if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
            *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
            CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
          }
          CMenuManager_SoundPlay(6);
          this_07 = (CMenuCera *)(*(CMenuCera **)(((unsigned char *)self) + 0x80));
          if (this_07 == (CMenuCera *)0x0) {
            this_07 = (CMenuCera *)(lift_new(0x390));
                    /* try { // try from 00440d20 to 00440d23 has its CatchHandler @ 00440de4 */
            CMenuCera_CMenuCera(this_07);
            *(CMenuCera **)(((unsigned char *)self) + 0x80) = this_07;
          }
          CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_07) + 8));
          lVar4 = *(long *)(((unsigned char *)self) + 0x80);
          *(undefined4 *)(lVar4 + 0x54) = 0;
          if (*(float *)(lVar4 + 0x50) == 1.0) {
            *(undefined4 *)(lVar4 + 0x50) = 0x3f666666;
          }
          *(undefined1 *)(lVar4 + 0x4c) = 1;
          CMenuTitle_enableControl(self,false);
          *(unsigned char *)((char *)((unsigned char *)self) + 0x162) = 0x1;
          *(undefined2 *)(((unsigned char *)self) + 0x160) = 0x101;
          puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
          pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
          if (pCVar5 == (CVPDataBase *)0x0) {
            pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440d94 to 00440d97 has its CatchHandler @ 00440de0 */
            CVPDataBase_CVPDataBase(pCVar5);
            *(CVPDataBase **)puVar2 = pCVar5;
          }
          CVPDataBase_setIsGoSeraficFlag(pCVar5,true);
          pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
          if (pCVar5 == (CVPDataBase *)0x0) {
            pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440dbc to 00440dbf has its CatchHandler @ 00440ddc */
            CVPDataBase_CVPDataBase(pCVar5);
            *(CVPDataBase **)puVar2 = pCVar5;
          }
          CVPDataBase_setOpeningSkipFlag(pCVar5,false);
          return;
        }
        pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
        if (pCVar5 == (CVPDataBase *)0x0) {
          pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440b78 to 00440b7b has its CatchHandler @ 00440df4 */
          CVPDataBase_CVPDataBase(pCVar5);
          *(CVPDataBase **)puVar2 = pCVar5;
        }
        CVPDataBase_setIsGoSeraficFlag(pCVar5,false);
        if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
          CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
        }
        CMenuManager_SoundPlay(6);
        this_06 = (CMenuNewGame *)(*(CMenuNewGame **)(((unsigned char *)self) + 0x68));
        if (this_06 == (CMenuNewGame *)0x0) {
          this_06 = (CMenuNewGame *)(lift_new(0xc0));
                    /* try { // try from 00440bc4 to 00440bc7 has its CatchHandler @ 00440df0 */
          CMenuNewGame_CMenuNewGame(this_06);
          *(CMenuNewGame **)(((unsigned char *)self) + 0x68) = this_06;
        }
        CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_06) + 8));
        lVar4 = *(long *)(((unsigned char *)self) + 0x68);
      }
      else {
        if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
          CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
        }
        CMenuManager_SoundPlay(0);
        this_02 = (CMenuLibrary *)(lift_new(0x130));
                    /* try { // try from 00440a60 to 00440a63 has its CatchHandler @ 00440e0c */
        CMenuLibrary_CMenuLibrary(this_02);
        *(CMenuLibrary **)(((unsigned char *)self) + 0x98) = this_02;
        CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_02) + 8));
        lVar4 = *(long *)(((unsigned char *)self) + 0x98);
      }
    }
    else {
      if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
        CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
      }
      CMenuManager_SoundPlay(0);
      this_01 = (CMenuDLCTop *)(lift_new(0xb0));
                    /* try { // try from 00440a04 to 00440a07 has its CatchHandler @ 00440e14 */
      CMenuDLCTop_CMenuDLCTop(this_01);
      *(CMenuDLCTop **)(((unsigned char *)self) + 0xa0) = this_01;
      CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_01) + 8));
      lVar4 = *(long *)(((unsigned char *)self) + 0xa0);
    }
  }
  else {
    pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar5 == (CVPDataBase *)0x0) {
      pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440934 to 00440937 has its CatchHandler @ 00440e08 */
      CVPDataBase_CVPDataBase(pCVar5);
      *(CVPDataBase **)puVar2 = pCVar5;
    }
    CVPDataBase_setIsGoSeraficFlag(pCVar5,false);
    pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar5 == (CVPDataBase *)0x0) {
      pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044095c to 0044095f has its CatchHandler @ 00440e04 */
      CVPDataBase_CVPDataBase(pCVar5);
      *(CVPDataBase **)puVar2 = pCVar5;
    }
    CVPDataBase_setOpeningSkipFlag(pCVar5,false);
    if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
    }
    CMenuManager_SoundPlay(6);
    this_05 = (CMenuContinue *)(*(CMenuContinue **)(((unsigned char *)self) + 0x70));
    if (this_05 == (CMenuContinue *)0x0) {
      this_05 = (CMenuContinue *)(lift_new(0x390));
                    /* try { // try from 004409a8 to 004409ab has its CatchHandler @ 00440e00 */
      CMenuContinue_CMenuContinue(this_05);
      *(CMenuContinue **)(((unsigned char *)self) + 0x70) = this_05;
    }
    CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_05) + 8));
    lVar4 = *(long *)(((unsigned char *)self) + 0x70);
  }
  *(undefined4 *)(lVar4 + 0x54) = 0;
  if (*(float *)(lVar4 + 0x50) == 1.0) {
    *(undefined4 *)(lVar4 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar4 + 0x4c) = 1;
  CMenuTitle_enableControl(self,false);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x162) = 0x1;
LAB_00440c14:
  *(undefined2 *)(((unsigned char *)self) + 0x160) = 0x101;
  return;
}


static lift_fn_register lift_reg_CMenuTitle_control(0x3407e0UL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_control));
