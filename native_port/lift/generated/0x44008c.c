#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x44008c

/* CMenuTitle_Action() */

void __thiscall CMenuTitle_Action(CMenuTitle *self)

{
  undefined4 uVar1;
  unsigned char CVar2;
  long lVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  ulong uVar7;
  undefined2 *puVar8;
  FrameWallNode *this_00;
  long *plVar9;
  CVPDataBase *pCVar10;
  CommonDialog *this_01;
  CSSBPManager *pCVar11;
  float fVar12;
  lift_vreg auVar13;
  float fVar14;
  long *local_d0 [11];
  long local_78;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar3 = tpidr_el0;
  local_78 = *(long *)(lVar3 + 0x28);
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar10 == (CVPDataBase *)0x0) {
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004400dc to 004400df has its CatchHandler @ 004407cc */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
  uVar7 = (decltype(uVar7))CVPDataBase_getOpeningMovieFlag(pCVar10);
  if ((uVar7 & 1) == 0) {
    uVar7 = (decltype(uVar7))CMenuBase_basicAction((CMenuBase *)self);
    puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    if ((uVar7 & 1) != 0) {
      if (*(CommonDialog **)(((unsigned char *)self) + 0xb8) == (CommonDialog *)0x0) {
        CMenuTitle_control(self);
      }
      else {
        iVar6 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0xb8));
        if (iVar6 == 2) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0xb8),10);
        }
        else if (iVar6 == 1) {
          fine_lib_AndroidManager_appTerminate();
        }
        uVar7 = (decltype(uVar7))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0xb8));
        if ((uVar7 & 1) != 0) {
          this_01 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0xb8));
          if (this_01 != (CommonDialog *)0x0) {
            CommonDialog_dtor(this_01);
            lift_delete(this_01);
          }
          *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
          pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
          if (pCVar11 == (CSSBPManager *)0x0) {
            pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00440374 to 00440377 has its CatchHandler @ 004407b4 */
            CSSBPManager_CSSBPManager(pCVar11);
            *(CSSBPManager **)puVar5 = pCVar11;
          }
          ((unsigned char *)pCVar11)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
        }
      }
    }
    plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x68));
    uVar7 = 0;
    local_d0[1] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x70);
    local_d0[2] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x88);
    // NOTE: hand-fixed: the NEON ext #8 swaps the halves of the 16 bytes at +0x90 (entries 3/4 = +0x98/+0x90).
    local_d0[4] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x90);
    local_d0[3] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x98);
    local_d0[6] = (long *)*(undefined8 *)(((unsigned char *)self) + 0xa8);
    local_d0[5] = (long *)*(undefined8 *)(((unsigned char *)self) + 0xa0);
    local_d0[7] = (long *)*(undefined8 *)(((unsigned char *)self) + 0xb0);
    // NOTE: hand-fixed, as above (entries 8/9 = +0x80/+0x78).
    local_d0[9] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x78);
    local_d0[8] = (long *)*(undefined8 *)(((unsigned char *)self) + 0x80);
    local_d0[0] = plVar9;
    do {
      if (plVar9 != (long *)0x0) {
        lift_icall((void *)(*plVar9 + 0x18), plVar9);
        if (*(char *)((long)plVar9 + 0x4c) == '\0') {
          if (((unsigned char *)self)[0x160] != (unsigned char)0x0) {
            lift_fcall(0x33fc40UL, self);  // NOTE: hand-fixed: CMenuTitle::reCheckMode by vaddr (its body is excluded)
            *(unsigned char *)((char *)((unsigned char *)self) + 0x162) = 0x0;
            *(undefined2 *)(((unsigned char *)self) + 0x160) = 0x100;
            if (*(char *)((long)plVar9 + 0x4c) != '\0') goto LAB_0044046c;
          }
          *(unsigned char *)((char *)((unsigned char *)self) + 0x180) = 0x1;
        }
LAB_0044046c:
        if ((*(float *)(plVar9 + 10) < 1.0) || (*(int *)((long)plVar9 + 0x5c) < 3))
        goto LAB_0044041c;
        switch(uVar7 & 0xffffffff) {
        case 0:
          if (*(long **)(((unsigned char *)self) + 0x68) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x68) + 8), *(long **)(((unsigned char *)self) + 0x68));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
          break;
        case 1:
          if (*(long **)(((unsigned char *)self) + 0x70) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x70) + 8), *(long **)(((unsigned char *)self) + 0x70));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
          break;
        case 2:
          if (*(long **)(((unsigned char *)self) + 0x88) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x88) + 8), *(long **)(((unsigned char *)self) + 0x88));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
          break;
        case 3:
          if (*(long **)(((unsigned char *)self) + 0x98) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x98) + 8), *(long **)(((unsigned char *)self) + 0x98));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
          break;
        case 4:
          if (*(long **)(((unsigned char *)self) + 0x90) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x90) + 8), *(long **)(((unsigned char *)self) + 0x90));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
          break;
        case 5:
          if (*(long **)(((unsigned char *)self) + 0xa0) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xa0) + 8), *(long **)(((unsigned char *)self) + 0xa0));
          }
          *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
          break;
        case 6:
          if (*(long **)(((unsigned char *)self) + 0xa8) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xa8) + 8), *(long **)(((unsigned char *)self) + 0xa8));
          }
          *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
          break;
        default:
          goto switchD_0044049c_caseD_7;
        case 8:
          if (*(long **)(((unsigned char *)self) + 0x80) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x80) + 8), *(long **)(((unsigned char *)self) + 0x80));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
          break;
        case 9:
          if (*(long **)(((unsigned char *)self) + 0x78) != (long *)0x0) {
            lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x78) + 8), *(long **)(((unsigned char *)self) + 0x78));
          }
          *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
        }
        CMenuTitle_enableControl(self,true);
switchD_0044049c_caseD_7:
        CMenuBase_SetActiveWindow((CMenuBase *)self,-1);
      }
LAB_0044041c:
      uVar7 = uVar7 + 1;
      if (uVar7 == 10) goto LAB_00440598;
      plVar9 = (long *)(local_d0[uVar7]);
    } while( true );
  }
  if (((unsigned char *)self)[0x168] == (unsigned char)0x0) {
    Lib_GameManager_setGameViewMode(0);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x168) = 0x1;
    // NOTE: hand-fixed: the opening-movie calls go to the C wrappers the binary calls (Lib_CPKManager_loadFileID
    // 0x2f775c, Lib_CRIMovieManager_* 0x2f7b54/0x2f7c98/0x2f7e48/0x2f7c2c/0x2f7eb4/0x2f7d04) with typed signatures.
    iVar6 = (int)lift_fcall(0x2f775cUL, 1, 0, (void **)(((unsigned char *)self) + 0x178));
    *(int *)(((unsigned char *)self) + 0x170) = iVar6;
    ((void (*)(const void *, int, float, float, float, float, void *, int))lift_resolve(0x2f7b54UL))
              (*(void **)(((unsigned char *)self) + 0x178),iVar6,*(float *)lift_load(&PTR_s_gameViewOffsetX_00bc2450, 0, 8),
               *(float *)lift_load(&PTR_s_gameViewOffsetYForRev_00bc0da8, 0, 8) + -1.0f,1280.0f,720.0f,
               *(void **)((unsigned char *)lift_load(&PTR_s_game_layer_00bc4868, 0, 8) + 8),0x20011);
    lift_fcall(0x2f7c98UL);
    *(undefined4 *)(((unsigned char *)self) + 0x16c) = 1;
  }
  else if (*(int *)(((unsigned char *)self) + 0x16c) == 2) {
    iVar6 = (int)lift_fcall(0x2f7e48UL);
    puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
    if (iVar6 != 0) {
      if (*(long *)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8) == 0) {
        puVar8 = (undefined2 *)(lift_new(0x74));
        *puVar8 = 0;
        *(undefined1 *)(puVar8 + 1) = 0;
        *(undefined1 *)(puVar8 + 0x38) = 0;
        *(undefined8 *)(puVar8 + 2) = 0;
        *(undefined8 *)((long)puVar8 + 9) = 0;
        *(undefined8 *)(puVar8 + 0xe) = 0;
        *(undefined8 *)(puVar8 + 10) = 0;
        *(undefined8 *)(puVar8 + 0x16) = 0;
        *(undefined8 *)(puVar8 + 0x12) = 0;
        *(undefined8 *)(puVar8 + 0x1e) = 0;
        *(undefined8 *)(puVar8 + 0x1a) = 0;
        *(undefined8 *)((long)puVar8 + 0x47) = 0;
        *(undefined8 *)((long)puVar8 + 0x3f) = 0;
        *(undefined8 *)(puVar8 + 0x2c) = 0;
        *(undefined8 *)(puVar8 + 0x28) = 0;
        *(undefined8 *)(puVar8 + 0x34) = 0;
        *(undefined8 *)(puVar8 + 0x30) = 0;
        *(undefined2 **)puVar5 = puVar8;
      }
      uVar7 = (decltype(uVar7))CCursor_IsRelease(-1);
      if ((uVar7 & 1) == 0) goto LAB_00440770;
    }
    if (0 < *(int *)(((unsigned char *)self) + 0x170)) {
      free(*(void **)(((unsigned char *)self) + 0x178));
      *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
      *(undefined4 *)(((unsigned char *)self) + 0x170) = 0;
      lift_fcall(0x2f7c2cUL);
      *(undefined4 *)(((unsigned char *)self) + 0x16c) = 0;
      pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
      if (pCVar10 == (CVPDataBase *)0x0) {
        pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440298 to 0044029b has its CatchHandler @ 004407b0 */
        CVPDataBase_CVPDataBase(pCVar10);
        *(CVPDataBase **)puVar4 = pCVar10;
      }
      CVPDataBase_setBackGroundColor(pCVar10,0xff,0xff,0xff);
      Lib_GameManager_setGameViewMode(1);
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),1.0);
      CMenuTitle_enableControl(self,true);
      pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
      if (pCVar10 == (CVPDataBase *)0x0) {
        pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004402e8 to 004402eb has its CatchHandler @ 004407ac */
        CVPDataBase_CVPDataBase(pCVar10);
        *(CVPDataBase **)puVar4 = pCVar10;
      }
      CVPDataBase_setOpeningMovieFlag(pCVar10,false);
      this_00 = (FrameWallNode *)FrameWallNode_getInstance();
      uVar7 = (decltype(uVar7))FrameWallNode_getIsSideFunc(this_00);
      if ((uVar7 & 1) != 0) {
        plVar9 = (long *)FrameWallNode_getInstance();
        lift_icall((void *)(*plVar9 + 0x160), plVar9,0);
      }
    }
  }
  else if ((*(int *)(((unsigned char *)self) + 0x16c) == 1) &&
          (iVar6 = (int)lift_fcall(0x2f7eb4UL), iVar6 == 0)) {
    lift_fcall(0x2f7d04UL);
    *(undefined4 *)(((unsigned char *)self) + 0x16c) = 2;
    pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
    if (pCVar10 == (CVPDataBase *)0x0) {
      pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440134 to 00440137 has its CatchHandler @ 004407a8 */
      CVPDataBase_CVPDataBase(pCVar10);
      *(CVPDataBase **)puVar4 = pCVar10;
    }
    CVPDataBase_setBackGroundOrder(pCVar10,0);
  }
LAB_00440770:
  if (*(long *)(lVar3 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
LAB_00440598:
  fVar12 = *(float *)(((unsigned char *)self) + 0x114);
  if (((unsigned char *)self)[0x180] == (unsigned char)0x0) {
    fVar12 = fVar12 + (0.0 - fVar12) / 30.0 + -0.01;
  }
  else {
    fVar12 = fVar12 + (1.0 - fVar12) / 30.0 + 0.01;
  }
  *(float *)(((unsigned char *)self) + 0x114) = fVar12;
  fVar14 = 1.0;
  if ((fVar12 <= 1.0) && (fVar14 = 0.0, 0.0 <= fVar12)) {
    fVar14 = fVar12;
  }
  *(float *)(((unsigned char *)self) + 0x114) = fVar14;
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
  if (pCVar10 == (CVPDataBase *)0x0) {
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440620 to 00440623 has its CatchHandler @ 004407c8 */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
  uVar7 = (decltype(uVar7))CVPDataBase_getIsEndTitleEndFlag(pCVar10);
  if ((uVar7 & 1) == 0) {
    if (((unsigned char *)self)[0x161] != (unsigned char)0x0) {
      fVar12 = *(float *)(((unsigned char *)self) + 0x164) + (1.0 - *(float *)(((unsigned char *)self) + 0x164)) / 10.0 + 0.01;
      *(float *)(((unsigned char *)self) + 0x164) = fVar12;
      if (1.0 < fVar12) {
        fVar12 = 1.0;
        *(undefined4 *)(((unsigned char *)self) + 0x164) = 0x3f800000;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x161) = 0x0;
      }
      CVar2 = ((unsigned char *)self)[0x162];
      if (*(long *)puVar4 == 0) {
        pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440698 to 0044069b has its CatchHandler @ 004407b8 */
        CVPDataBase_CVPDataBase(pCVar10);
        *(CVPDataBase **)puVar4 = pCVar10;
        fVar12 = *(float *)(((unsigned char *)self) + 0x164);
      }
      fVar14 = 1.0 - fVar12;
      if (CVar2 != (unsigned char)0x0) {
        fVar14 = fVar12;
      }
      CVPDataBase_changeCommonBackScreenAlpha(fVar14);
    }
    pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
    uVar1 = *(undefined4 *)(((unsigned char *)self) + 0x114);
    if (pCVar11 == (CSSBPManager *)0x0) {
      pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004406d0 to 004406d3 has its CatchHandler @ 004407c0 */
      CSSBPManager_CSSBPManager(pCVar11);
      *(CSSBPManager **)puVar5 = pCVar11;
    }
    *(undefined4 *)(((unsigned char *)pCVar11) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = uVar1;
  }
  pCVar10 = (CVPDataBase *)(*(CVPDataBase **)puVar4);
  if (pCVar10 == (CVPDataBase *)0x0) {
    pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440710 to 00440713 has its CatchHandler @ 004407c4 */
    CVPDataBase_CVPDataBase(pCVar10);
    *(CVPDataBase **)puVar4 = pCVar10;
  }
  uVar7 = (decltype(uVar7))CVPDataBase_getPrologFlag(pCVar10);
  if ((uVar7 & 1) != 0) {
    LiteDrawScreenFill_draw(0xffffffff);
    pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
    if (pCVar11 == (CSSBPManager *)0x0) {
      pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00440740 to 00440743 has its CatchHandler @ 004407bc */
      CSSBPManager_CSSBPManager(pCVar11);
      *(CSSBPManager **)puVar5 = pCVar11;
    }
    *(undefined4 *)(((unsigned char *)pCVar11) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = 0x3f800000;
  }
  goto LAB_00440770;
}


static lift_fn_register lift_reg_CMenuTitle_Action(0x34008cUL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_Action));
