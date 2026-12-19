#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long FUN_004932bc(...);
// CMenuCampCharaList @ 0x491b48

/* CMenuCampCharaList_CMenuCampCharaList(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaList_CMenuCampCharaList(CMenuCampCharaList *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  bool bVar1;
  int iVar2;
  CMenuCampCharaList *pCVar3;
  void *pvVar4;
  char *pcVar5;
  undefined8 *puVar6;
  long lVar7;
  undefined *puVar8;
  undefined4 uVar9;
  int iVar10;
  ScrollModule *this_00;
  Node *pNVar11;
  undefined8 uVar12;
  uint uVar13;
  long lVar14;
  undefined8 *puVar15;
  long lVar16;
  ulong uVar17;
  void
  *this_01;
  int iVar18;
  StInfoSSAE *this_02;
  CSprSSBP *pCVar19;
  undefined8 uVar20;
  int iVar21;
  CSSBPManager *this_03;
  ulong uVar22;
  int iVar23;
  int iVar24;
  long lVar25;
  long lVar26;
  float fVar27;
  float fVar28;
  int local_2bc;
    alignas(8) unsigned char frame_2a8[0x18];
  undefined8 local_290;
  int iStack_288;
  undefined4 uStack_284;
    alignas(8) unsigned char frame_280[0x18];
  StInfoSSAE *local_190 [21];
  uint local_e4;
  uint local_e0;
  char local_b7;
  char acStack_a0 [16];
  long local_90;
  
  lVar7 = tpidr_el0;
  local_90 = *(long *)(lVar7 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3ca0) + 0x10;
  this_01 = (void
             *)(((unsigned char *)self) + 0x98);
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)this_01 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2c;
                    /* try { // try from 00491bbc to 00491bd7 has its CatchHandler @ 00492df4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_List");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00491bdc to 00491c0b has its CatchHandler @ 00492ddc */
  ScrollModule_ScrollModule(this_00,640.0,390.0,0x271a,1218.0,592.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 200) = this_00;
                    /* try { // try from 00491c10 to 00491c37 has its CatchHandler @ 00492df4 */
  ScrollModule_addScrollBar(this_00,0x271a,0.0);
  puVar8 = (decltype(puVar8))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_03 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_03 == (CSSBPManager *)0x0) {
    this_03 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00491c3c to 00491c3f has its CatchHandler @ 00492dc4 */
    CSSBPManager_CSSBPManager(this_03);
    *(CSSBPManager **)puVar8 = this_03;
  }
                    /* try { // try from 00491c44 to 00491c7b has its CatchHandler @ 00492df4 */
  uVar9 = (decltype(uVar9))CSSBPManager_CreateGroup(this_03);
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar9;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaListPosTbl_00bc55b0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),3,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00491c88 to 00491ccf has its CatchHandler @ 00492de8 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  }
  this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x90) = this_02;
                    /* try { // try from 00491cd8 to 00491cff has its CatchHandler @ 00492df4 */
  fVar27 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_02,fVar27,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),1,false);
  iVar21 = 0;
  iVar23 = 0;
  pCVar3 = (CMenuCampCharaList *)(((unsigned char *)self) + 0xa0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  local_2bc = 0;
  iVar2 = 0;
  do {
                    /* try { // try from 00491d54 to 00491d5b has its CatchHandler @ 00492e4c */
    iVar10 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
    if (iVar10 != 0) {
      pCVar19 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00491d70 to 00491e93 has its CatchHandler @ 00492e78 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
      local_290 = CSprSSBP_CreateSSAE(pCVar19,"camp_btn_chara03",0x2788,pNVar11);
      puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xa0));
      iStack_288 = iVar10;
      if (puVar6 == *(undefined8 **)(((unsigned char *)self) + 0xa8)) {
        lift_vector_push_back<CMenuCampCharaList::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_290);
        puVar15 = (undefined8 *)(*(undefined8 **)pCVar3);
      }
      else {
        puVar15 = (undefined8 *)(puVar6 + 2);
        puVar6[1] = (undefined8)(CONCAT44(uStack_284,iVar10));
        *puVar6 = (undefined8)(local_290);
        *(undefined8 **)pCVar3 = puVar15;
      }
      uVar22 = (ulong)iVar2;
      if ((ulong)((long)puVar15 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492c38 to 00492c5f has its CatchHandler @ 00492db0 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      lVar25 = uVar22 * 0x10;
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"01_wait",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"02_tap",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"03_none",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"04_wait_dead",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"05_tap_dead",0);
                    /* try { // try from 00491e98 to 00491ebb has its CatchHandler @ 00492e64 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_2a8),acStack_a0);
                    /* try { // try from 00491ebc to 00491ecf has its CatchHandler @ 00492e84 */
      lift_string_append(((lift_string *)frame_2a8),"/",1);
                    /* try { // try from 00491ed8 to 00491efb has its CatchHandler @ 00492e60 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      uVar17 = (ulong)((byte)((unsigned char *)frame_280)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_280) | 1);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        uVar17 = (*((ulong *)((char *)frame_280 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 00491f14 to 00491f1b has its CatchHandler @ 00492e18 */
      lift_string_append(((lift_string *)frame_2a8),pcVar5,uVar17);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492c60 to 00492cbf has its CatchHandler @ 00492db8 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      pvVar4 = (void *)((ulong)((lift_string *)frame_2a8) | 1);
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        pvVar4 = (*((void **)((char *)frame_2a8 + 0x10)));
      }
                    /* try { // try from 00491f58 to 00491f5f has its CatchHandler @ 00492e84 */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(*(long *)this_01 + lVar25),(char *)0x2,pvVar4);
                    /* try { // try from 00491f68 to 00491f73 has its CatchHandler @ 00492e3c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      lVar14 = *(long *)this_01;
      uVar17 = *(long *)pCVar3 - lVar14 >> 4;
      if (local_e4 == 0) {
        if (uVar17 <= uVar22) {
                    /* try { // try from 00492d68 to 00492d87 has its CatchHandler @ 00492db8 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(lVar14 + lVar25),4,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),3,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FLabel_setColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x978),1,0xa7,0x1e,0x1b);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
        if (uVar17 <= uVar22) {
                    /* try { // try from 00492d48 to 00492d57 has its CatchHandler @ 00492db8 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
                    /* try { // try from 00491f98 to 00492063 has its CatchHandler @ 00492e84 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(lVar14 + lVar25),1,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar25),0,false);
      }
                    /* try { // try from 00492074 to 0049207f has its CatchHandler @ 00492e40 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      uVar13 = local_e0;
                    /* try { // try from 0049208c to 00492097 has its CatchHandler @ 00492e44 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      if ((*((int *)((char *)frame_280 + 0x4))) < (int)uVar13) {
                    /* try { // try from 004920ac to 004920b7 has its CatchHandler @ 00492dfc */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
        iVar18 = 1;
        uVar13 = local_e4;
        if (9 < (int)local_e4) {
          do {
            iVar18 = iVar18 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
                    /* try { // try from 004920ec to 004920f7 has its CatchHandler @ 00492df8 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
        iVar24 = 1;
        uVar13 = local_e0;
        if (9 < (int)local_e0) {
          do {
            iVar24 = iVar24 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
        iVar18 = iVar18 + 2;
        do {
          if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492c18 to 00492c27 has its CatchHandler @ 00492dc0 */
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
                    /* try { // try from 00492144 to 00492187 has its CatchHandler @ 00492e8c */
          FLabel_setColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x978),iVar18,5,0x65,6);
          if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x978),iVar18,0x8b,0xcc,
                     0x8b);
          iVar24 = iVar24 + -1;
          iVar18 = iVar18 + 1;
        } while (iVar24 != 0);
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 004921ac to 00492257 has its CatchHandler @ 00492e84 */
      CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)(*(long *)this_01 + lVar25),-0x120,-0x4c,0x120,0x4c);
      lVar14 = *(long *)this_01;
      uVar17 = *(long *)pCVar3 - lVar14 >> 4;
      if (uVar17 <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      if (*(char *)(*(long *)(lVar14 + lVar25) + 5) != '\0') {
        *(undefined1 *)(*(long *)(lVar14 + lVar25) + 6) = 1;
        lVar14 = *(long *)this_01;
        uVar17 = *(long *)pCVar3 - lVar14 >> 4;
      }
      if (uVar17 <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar20 = *(undefined8 *)(lVar14 + lVar25);
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      CSprSSBP_StInfoSSAE_SetString((int)uVar20,(char *)0x0,uVar12);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionY(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x8d8),4.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar25);
                    /* try { // try from 00492278 to 0049229b has its CatchHandler @ 00492e5c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar10);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      pcVar5 = (char *)((ulong)((lift_string *)frame_280) | 1);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        pcVar5 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 004922ac to 004922b7 has its CatchHandler @ 00492e14 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x1,pcVar5);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 004922e4 to 00492403 has its CatchHandler @ 00492e84 */
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x978),14.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar25) + 0x928),14.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      fVar27 = (float)local_2bc * 585.0 + 347.0;
      fVar28 = (float)iVar23 * 171.0 + 191.5;
      CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(*(long *)this_01 + lVar25),fVar27,fVar28);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(*(long *)this_01 + lVar25),"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar10 * 2 + -2) * 4),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar10 * 2 + -1) * 4));
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(*(long *)this_01 + lVar25),*(int *)(((unsigned char *)self) + 0x60));
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 200),*(StInfoSSAE **)(*(long *)this_01 + lVar25));
      pCVar19 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00492414 to 00492493 has its CatchHandler @ 00492e74 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
      ((unsigned char *)local_190)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar19,"camp_icon_pt",0x2789,pNVar11);
      CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_190)[0],"pt",0);
      CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_190)[0],fVar27,fVar28);
      CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_190)[0],*(int *)(((unsigned char *)self) + 0x60));
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 200),((unsigned char *)local_190)[0]);
      puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      if (puVar6 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
        lift_vector_push_back<CMenuCampCharaList::CHARA_BUTTON_TAG>((void
                    *)(((unsigned char *)self) + 0xb0),(CHARA_BUTTON_TAG *)local_190);
      }
      else {
        *puVar6 = (undefined8)(((unsigned char *)local_190)[0]);
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar6 + 1;
      }
      iVar10 = 0;
      if (local_2bc == 1) {
        iVar23 = iVar23 + 1;
      }
      else {
        iVar10 = local_2bc + 1;
      }
      iVar2 = iVar2 + 1;
      local_2bc = iVar10;
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2a8 + 0x10))));
      }
    }
    iVar21 = iVar21 + 1;
  } while (iVar21 != 4);
  lVar25 = 0;
  do {
    lVar14 = lVar25 + 1;
    iVar21 = (int)lVar14;
                    /* try { // try from 00492504 to 0049250f has its CatchHandler @ 00492e48 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
    if (local_b7 == '\x01') {
      pCVar19 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00492528 to 0049264b has its CatchHandler @ 00492e70 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
      local_290 = CSprSSBP_CreateSSAE(pCVar19,"camp_btn_chara03",0x2788,pNVar11);
      puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xa0));
      iStack_288 = iVar21;
      if (puVar6 == *(undefined8 **)(((unsigned char *)self) + 0xa8)) {
        lift_vector_push_back<CMenuCampCharaList::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_290);
        puVar15 = (undefined8 *)(*(undefined8 **)pCVar3);
      }
      else {
        puVar15 = (undefined8 *)(puVar6 + 2);
        puVar6[1] = (undefined8)(CONCAT44(uStack_284,iVar21));
        *puVar6 = (undefined8)(local_290);
        *(undefined8 **)pCVar3 = puVar15;
      }
      uVar22 = (ulong)iVar2;
      if ((ulong)((long)puVar15 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492cc0 to 00492ce7 has its CatchHandler @ 00492dac */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      lVar26 = uVar22 * 0x10;
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"01_wait",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"02_tap",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"03_none",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"04_wait_dead",0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"05_tap_dead",0);
                    /* try { // try from 00492650 to 00492673 has its CatchHandler @ 00492e58 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_2a8),acStack_a0);
                    /* try { // try from 00492674 to 00492687 has its CatchHandler @ 00492e80 */
      lift_string_append(((lift_string *)frame_2a8),"/",1);
                    /* try { // try from 0049268c to 004926af has its CatchHandler @ 00492e54 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      uVar17 = (ulong)((byte)((unsigned char *)frame_280)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_280) | 1);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        uVar17 = (*((ulong *)((char *)frame_280 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 004926c8 to 004926cf has its CatchHandler @ 00492e04 */
      lift_string_append(((lift_string *)frame_2a8),pcVar5,uVar17);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492ce8 to 00492d47 has its CatchHandler @ 00492db4 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      pvVar4 = (void *)((ulong)((lift_string *)frame_2a8) | 1);
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        pvVar4 = (*((void **)((char *)frame_2a8 + 0x10)));
      }
                    /* try { // try from 0049270c to 00492713 has its CatchHandler @ 00492e80 */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(*(long *)this_01 + lVar26),(char *)0x2,pvVar4);
                    /* try { // try from 00492718 to 00492723 has its CatchHandler @ 00492e0c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      lVar16 = *(long *)this_01;
      uVar17 = *(long *)pCVar3 - lVar16 >> 4;
      if (local_e4 == 0) {
        if (uVar17 <= uVar22) {
                    /* try { // try from 00492d88 to 00492da7 has its CatchHandler @ 00492db4 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(lVar16 + lVar26),4,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),3,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FLabel_setColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x978),1,0xa7,0x1e,0x1b);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
        if (uVar17 <= uVar22) {
                    /* try { // try from 00492d58 to 00492d67 has its CatchHandler @ 00492db4 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
                    /* try { // try from 00492748 to 00492813 has its CatchHandler @ 00492e80 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(lVar16 + lVar26),1,false);
        if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar26),0,false);
      }
                    /* try { // try from 00492820 to 0049282b has its CatchHandler @ 00492e08 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      uVar13 = local_e0;
                    /* try { // try from 00492838 to 00492843 has its CatchHandler @ 00492e10 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      if ((*((int *)((char *)frame_280 + 0x4))) < (int)uVar13) {
                    /* try { // try from 00492854 to 0049285f has its CatchHandler @ 00492df0 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
        iVar10 = 1;
        uVar13 = local_e4;
        if (9 < (int)local_e4) {
          do {
            iVar10 = iVar10 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
                    /* try { // try from 00492890 to 0049289b has its CatchHandler @ 00492dec */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
        iVar18 = 1;
        uVar13 = local_e0;
        if (9 < (int)local_e0) {
          do {
            iVar18 = iVar18 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
        iVar10 = iVar10 + 2;
        do {
          if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* try { // try from 00492c28 to 00492c37 has its CatchHandler @ 00492dbc */
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
                    /* try { // try from 004928e8 to 0049292b has its CatchHandler @ 00492e88 */
          FLabel_setColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x978),iVar10,5,0x65,6);
          if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x978),iVar10,0x8b,0xcc,
                     0x8b);
          iVar18 = iVar18 + -1;
          iVar10 = iVar10 + 1;
        } while (iVar18 != 0);
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 00492950 to 004929f7 has its CatchHandler @ 00492e80 */
      CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)(*(long *)this_01 + lVar26),-0x120,-0x4c,0x120,0x4c);
      lVar16 = *(long *)this_01;
      uVar17 = *(long *)pCVar3 - lVar16 >> 4;
      if (uVar17 <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      if (*(char *)(*(long *)(lVar16 + lVar26) + 5) != '\0') {
        *(undefined1 *)(*(long *)(lVar16 + lVar26) + 6) = 1;
        lVar16 = *(long *)this_01;
        uVar17 = *(long *)pCVar3 - lVar16 >> 4;
      }
      if (uVar17 <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar20 = *(undefined8 *)(lVar16 + lVar26);
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      CSprSSBP_StInfoSSAE_SetString((int)uVar20,(char *)0x0,uVar12);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionY(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x8d8),4.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar26);
                    /* try { // try from 00492a14 to 00492a37 has its CatchHandler @ 00492e50 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar21);
      FUN_004932bc(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      pcVar5 = (char *)((ulong)((lift_string *)frame_280) | 1);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        pcVar5 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 00492a48 to 00492a53 has its CatchHandler @ 00492e00 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x1,pcVar5);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 00492a80 to 00492b8f has its CatchHandler @ 00492e80 */
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x978),14.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar26) + 0x928),14.0);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(*(long *)this_01 + lVar26),(float)local_2bc * 585.0 + 347.0,
                 (float)iVar23 * 171.0 + 191.5);
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(*(long *)this_01 + lVar26),*(int *)(((unsigned char *)self) + 0x60));
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(*(long *)this_01 + lVar26),"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + lVar25 * 8),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (lVar25 << 3 | 4)));
      if ((ulong)(*(long *)pCVar3 - *(long *)this_01 >> 4) <= uVar22) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 200),*(StInfoSSAE **)(*(long *)this_01 + lVar26));
      iVar21 = 0;
      if (local_2bc == 1) {
        iVar23 = iVar23 + 1;
      }
      else {
        iVar21 = local_2bc + 1;
      }
      iVar2 = iVar2 + 1;
      local_2bc = iVar21;
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2a8 + 0x10))));
      }
    }
    lVar25 = lVar14;
    if (lVar14 == 0x19) {
                    /* try { // try from 00492bcc to 00492bd3 has its CatchHandler @ 00492dd8 */
      ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 200),0x10);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar7 + 0x28) != local_90) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampCharaList_CMenuCampCharaList(0x391b48UL, (void *)static_cast<void (*)(CMenuCampCharaList *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaList_CMenuCampCharaList));
