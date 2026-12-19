#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
/* NOTE: hand-fixed: UNK_00b81b58 is the default StSSAETbl (data image). */
#define UNK_00b81b58 LIFT_DATA_AT(0xa81b58)
// init @ 0x43f6f4

/* WARNING: Removing unreachable block (ram,0x0043f7f4) */
/* CMenuTitle_init(int) */

void __thiscall CMenuTitle_init(CMenuTitle *self,int param_1)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  CVPDataBase *pCVar4;
  CSprSSBP *this_00;
  ulong uVar5;
  FrameWallNode *this_01;
  long *plVar6;
  StSSAETbl *pSVar7;
  StInfoSSAE *this_02;
  StSaveData *this_03;
  CMenuSave *this_04;
  CSSBPManager *this_05;
  long lVar8;
  undefined8 local_60;
  long local_58;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
    pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f740 to 0043f743 has its CatchHandler @ 0043fb68 */
    CVPDataBase_CVPDataBase(pCVar4);
    *(CVPDataBase **)puVar2 = pCVar4;
  }
  CVPDataBase_removeLoadLogo();
  *(int *)(((unsigned char *)self) + 0x10c) = param_1;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  if (param_1 == 2) {
    pSVar7 = (StSSAETbl *)&DAT_00b83028;
  }
  else if (param_1 == 1) {
    pSVar7 = (StSSAETbl *)&DAT_00b825c0;
  }
  else {
    pSVar7 = (StSSAETbl *)&UNK_00b81b58;
  }
  this_05 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  local_60 = (decltype(local_60))lift_load(&DAT_009e2ba8, 0, 8);
  if (this_05 == (CSSBPManager *)0x0) {
    this_05 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f7ac to 0043f7af has its CatchHandler @ 0043fb64 */
    CSSBPManager_CSSBPManager(this_05);
    *(CSSBPManager **)puVar3 = this_05;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_05,1);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,pSVar7,(StInfoSSAE **)(((unsigned char *)self) + 0x118),8,(StAutoBindOption *)&local_60,
             *(void **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10));
  lVar8 = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x0;
  do {
    this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar8 * 8 + 0x118));
    if (this_02 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(this_02,*(int *)(((unsigned char *)self) + 0x60));
      if (((uint)lVar8 < 6) || ((uint)lVar8 == 7)) {
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_02,1,false);
        *(undefined2 *)(((unsigned char *)this_02) + 5) = 0x101;
      }
    }
    do {
      lVar8 = lVar8 + 1;
      if (lVar8 == 8) {
        if (*(long *)puVar2 == 0) {
          pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f860 to 0043f863 has its CatchHandler @ 0043fb58 */
          CVPDataBase_CVPDataBase(pCVar4);
          *(CVPDataBase **)puVar2 = pCVar4;
        }
        CVPDataBase_setBackGroundAlpha(1.0);
        pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
        if (pCVar4 == (CVPDataBase *)0x0) {
          pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f88c to 0043f88f has its CatchHandler @ 0043fb54 */
          CVPDataBase_CVPDataBase(pCVar4);
          *(CVPDataBase **)puVar2 = pCVar4;
        }
        CVPDataBase_setBackGroundColor(pCVar4,0xff,0xff,0xff);
        pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
        if (pCVar4 == (CVPDataBase *)0x0) {
          pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f8bc to 0043f8bf has its CatchHandler @ 0043fb50 */
          CVPDataBase_CVPDataBase(pCVar4);
          *(CVPDataBase **)puVar2 = pCVar4;
        }
        uVar5 = (decltype(uVar5))CVPDataBase_getOpeningMovieFlag(pCVar4);
        if ((uVar5 & 1) != 0) {
          this_01 = (FrameWallNode *)FrameWallNode_getInstance();
          uVar5 = (decltype(uVar5))FrameWallNode_getIsSideFunc(this_01);
          if ((uVar5 & 1) != 0) {
            plVar6 = (long *)FrameWallNode_getInstance();
            lift_icall((void *)(*plVar6 + 0x160), plVar6,1);
          }
          pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
          if (pCVar4 == (CVPDataBase *)0x0) {
            pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f904 to 0043f907 has its CatchHandler @ 0043fb44 */
            CVPDataBase_CVPDataBase(pCVar4);
            *(CVPDataBase **)puVar2 = pCVar4;
          }
          CVPDataBase_setBackGroundColor(pCVar4,0,0,0);
          pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
          if (pCVar4 == (CVPDataBase *)0x0) {
            pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f934 to 0043f937 has its CatchHandler @ 0043fb40 */
            CVPDataBase_CVPDataBase(pCVar4);
            *(CVPDataBase **)puVar2 = pCVar4;
          }
          CVPDataBase_setBackGroundOrder(pCVar4,30000);
          CMenuTitle_enableControl(self,false);
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x118) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x120) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x128) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x130) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x138) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x140) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x148) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),0.0);
          }
          if (*(StInfoSSAE **)(((unsigned char *)self) + 0x150) != (StInfoSSAE *)0x0) {
            CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),0.0);
          }
        }
        puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
        this_03 = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
        if (this_03 == (StSaveData *)0x0) {
          this_03 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 0043f9f0 to 0043f9f3 has its CatchHandler @ 0043fb4c */
          CVPSystemData_StSaveData_StSaveData(this_03);
          *(StSaveData **)puVar3 = this_03;
        }
        *(ushort *)(((unsigned char *)this_03) + 0xfc) = *(ushort *)(((unsigned char *)this_03) + 0xfc) | 1;
        *(undefined4 *)(((unsigned char *)self) + 0x110) = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x168) = 0x0;
        *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
        pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
        if (pCVar4 == (CVPDataBase *)0x0) {
          pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043fa38 to 0043fa3b has its CatchHandler @ 0043fb48 */
          CVPDataBase_CVPDataBase(pCVar4);
          *(CVPDataBase **)puVar2 = pCVar4;
        }
        uVar5 = (decltype(uVar5))CVPDataBase_getIsCheckTitleSave(pCVar4);
        if ((uVar5 & 1) != 0) {
          pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
          if (pCVar4 == (CVPDataBase *)0x0) {
            pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043fa60 to 0043fa63 has its CatchHandler @ 0043fb3c */
            CVPDataBase_CVPDataBase(pCVar4);
            *(CVPDataBase **)puVar2 = pCVar4;
          }
          CVPDataBase_setIsCheckTitleSave(pCVar4,false);
          if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
            *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x1;
            CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
            this_04 = (CMenuSave *)(*(CMenuSave **)(((unsigned char *)self) + 0x78));
          }
          else {
            this_04 = (CMenuSave *)(*(CMenuSave **)(((unsigned char *)self) + 0x78));
          }
          if (this_04 == (CMenuSave *)0x0) {
            this_04 = (CMenuSave *)(lift_new(0x390));
                    /* try { // try from 0043fab0 to 0043fab7 has its CatchHandler @ 0043fb38 */
            CMenuSave_CMenuSave(this_04,true);
            *(CMenuSave **)(((unsigned char *)self) + 0x78) = this_04;
          }
          CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_04) + 8));
          lVar8 = *(long *)(((unsigned char *)self) + 0x78);
          *(undefined4 *)(lVar8 + 0x54) = 0;
          if (*(float *)(lVar8 + 0x50) == 1.0) {
            *(undefined4 *)(lVar8 + 0x50) = 0x3f666666;
          }
          *(undefined1 *)(lVar8 + 0x4c) = 1;
          CMenuTitle_enableControl(self,false);
          *(unsigned char *)((char *)((unsigned char *)self) + 0x162) = 0x1;
          *(undefined2 *)(((unsigned char *)self) + 0x160) = 0x101;
        }
        if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
          __stack_chk_fail();
        }
        return;
      }
    } while (lVar8 == 6);
  } while( true );
}


static lift_fn_register lift_reg_CMenuTitle_init(0x33f6f4UL, (void *)static_cast<void (*)(CMenuTitle *, int)>(&CMenuTitle_init));
