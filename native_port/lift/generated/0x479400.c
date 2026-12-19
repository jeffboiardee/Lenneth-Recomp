#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long FUN_0047b4b8(...);
// CMenuCampGod @ 0x479400

/* CMenuCampGod_CMenuCampGod(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampGod_CMenuCampGod(CMenuCampGod *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  CMenuCampGod *pCVar1;
  void *pvVar2;
  int iVar3;
  undefined8 *puVar4;
  ulong *puVar5;
  long lVar6;
  undefined *puVar7;
  bool bVar8;
  undefined4 uVar9;
  uint uVar10;
  ScrollModule *this_00;
  Node *pNVar11;
  undefined8 uVar12;
  long lVar13;
  undefined8 *puVar14;
  ulong uVar15;
  ulong uVar16;
  void *this_01;
  StInfoSSAE *this_02;
  int iVar17;
  int iVar18;
  CSSBPManager *this_03;
  float *pfVar19;
  int iVar20;
  CSprSSBP *pCVar21;
  undefined8 uVar22;
  long lVar23;
  ulong uVar24;
  float fVar25;
  float fVar26;
  int local_1c4;
    alignas(8) unsigned char frame_1b8[0x18];
  undefined8 local_1a0;
  uint uStack_198;
  undefined4 uStack_194;
  StInfoSSAE *local_190 [2];
  void *local_180;
  char local_b7;
  char acStack_a0 [16];
  long local_90;
  
  lVar6 = tpidr_el0;
  local_90 = *(long *)(lVar6 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar7 = (decltype(puVar7))lift_load(&PTR_vtable_00bc0628, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined **)self = puVar7 + 0x10;
  this_01 = (void *
            )(((unsigned char *)self) + 0xa0);
  *(undefined8 *)this_01 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x22;
                    /* try { // try from 00479474 to 0047948f has its CatchHandler @ 0047a088 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_God");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00479494 to 004794c7 has its CatchHandler @ 0047a06c */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x271a,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xe0) = this_00;
                    /* try { // try from 004794cc to 004794f3 has its CatchHandler @ 0047a088 */
  ScrollModule_addScrollBar(this_00,0x271a,0.0);
  puVar7 = (decltype(puVar7))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_03 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_03 == (CSSBPManager *)0x0) {
    this_03 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004794f8 to 004794fb has its CatchHandler @ 0047a054 */
    CSSBPManager_CSSBPManager(this_03);
    *(CSSBPManager **)puVar7 = this_03;
  }
                    /* try { // try from 00479500 to 0047953b has its CatchHandler @ 0047a088 */
  uVar9 = (decltype(uVar9))CSSBPManager_CreateGroup(this_03);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampGodPosTbl_00bc17d8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),4,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00479548 to 004795ab has its CatchHandler @ 0047a07c */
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
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  }
  this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x98) = this_02;
                    /* try { // try from 004795b4 to 0047961b has its CatchHandler @ 0047a088 */
  fVar25 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_02,fVar25,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x88),(char *)0x1,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes5_00bc0040, 0, 8));
  iVar18 = 0;
  iVar17 = 0;
  iVar20 = 0;
  pCVar1 = (CMenuCampGod *)(((unsigned char *)self) + 0xa8);
  local_1c4 = 0;
  do {
                    /* try { // try from 00479690 to 00479697 has its CatchHandler @ 0047a0c8 */
    uVar10 = (decltype(uVar10))CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar18);
    if ((0x18 < uVar10) || ((1 << (ulong)(uVar10 & 0x1f) & 0x1000007U) == 0)) {
      pCVar21 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 004796c4 to 0047986b has its CatchHandler @ 0047a0d8 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xe0));
      local_1a0 = CSprSSBP_CreateSSAE(pCVar21,"camp_btn_chara05",0x2788,pNVar11);
      puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xa8));
      uStack_198 = uVar10;
      if (puVar4 == *(undefined8 **)(((unsigned char *)self) + 0xb0)) {
        lift_vector_push_back<CMenuCampGod::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_1a0)
        ;
        puVar14 = (undefined8 *)(*(undefined8 **)pCVar1);
      }
      else {
        puVar14 = (undefined8 *)(puVar4 + 2);
        puVar4[1] = (undefined8)(CONCAT44(uStack_194,uVar10));
        *puVar4 = (undefined8)(local_1a0);
        *(undefined8 **)pCVar1 = puVar14;
      }
      uVar24 = (ulong)iVar20;
      if ((ulong)((long)puVar14 - *(long *)this_01 >> 4) <= uVar24) {
                    /* try { // try from 00479fd0 to 0047a047 has its CatchHandler @ 0047a04c */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      lVar23 = uVar24 * 0x10;
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"01_wait",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"02_tap",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"03_none",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)(*(long *)this_01 + lVar23),-0x120,-0x4c,0x120,0x4c);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),1,false);
      lVar13 = *(long *)this_01;
      uVar15 = *(long *)pCVar1 - lVar13 >> 4;
      if (uVar15 <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      if (*(char *)(*(long *)(lVar13 + lVar23) + 5) != '\0') {
        *(undefined1 *)(*(long *)(lVar13 + lVar23) + 6) = 1;
        lVar13 = *(long *)this_01;
        uVar15 = *(long *)pCVar1 - lVar13 >> 4;
      }
      if (uVar15 <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionY(*(FLabel **)(*(long *)(lVar13 + lVar23) + 0x8d8),4.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar22 = *(undefined8 *)(*(long *)this_01 + lVar23);
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      CSprSSBP_StInfoSSAE_SetString((int)uVar22,(char *)0x0,uVar12);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar23);
                    /* try { // try from 00479888 to 004798ab has its CatchHandler @ 0047a0c0 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      FUN_0047b4b8(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_1b8),acStack_a0);
      pvVar2 = (void *)((ulong)((lift_string *)frame_1b8) | 1);
      if (((byte)((unsigned char *)frame_1b8)[0] & 1) != 0) {
        pvVar2 = (*((void **)((char *)frame_1b8 + 0x10)));
      }
                    /* try { // try from 004798c0 to 004798cb has its CatchHandler @ 0047a084 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x1,pvVar2);
      if (((byte)((unsigned char *)frame_1b8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_1b8 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar23);
                    /* try { // try from 004798f8 to 00479917 has its CatchHandler @ 0047a0bc */
      CampDataBaseManager_GetHeroAptitude(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      FUN_0047b4b8(acStack_a0);
      lift_string_lift_string
                ((lift_string *)
                 local_190,acStack_a0);
      pvVar2 = (void *)((ulong)local_190 | 1);
      if (((ulong)((unsigned char *)local_190)[0] & 1) != 0) {
        pvVar2 = local_180;
      }
                    /* try { // try from 0047992c to 00479937 has its CatchHandler @ 0047a080 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x2,pvVar2);
      if (((ulong)((unsigned char *)local_190)[0] & 1) != 0) {
        lift_delete(local_180);
      }
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 00479964 to 00479a57 has its CatchHandler @ 0047a0d8 */
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar23) + 0x928),14.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar23) + 0x978),14.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      fVar25 = (float)local_1c4 * 586.0 + 347.0;
      fVar26 = (float)iVar17 * 166.0 + 251.0;
      CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(*(long *)this_01 + lVar23),fVar25,fVar26);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(int)(uVar10 * 2 + -2) * 4),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(int)(uVar10 * 2 + -1) * 4));
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar24) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(*(long *)this_01 + lVar23),*(int *)(((unsigned char *)self) + 0x60));
      pCVar21 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00479a64 to 00479acb has its CatchHandler @ 0047a0cc */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xe0));
      ((unsigned char *)local_190)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar21,"camp_icon_pt",0x2789,pNVar11);
      CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_190)[0],"pt",0);
      CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_190)[0],fVar25,fVar26);
      CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_190)[0],*(int *)(((unsigned char *)self) + 0x60));
      puVar5 = (ulong *)(*(ulong **)(((unsigned char *)self) + 200));
      if (puVar5 == *(ulong **)(((unsigned char *)self) + 0xd0)) {
        lift_vector_push_back<CMenuCampGod::CHARA_BUTTON_TAG>((void
                    *)(((unsigned char *)self) + 0xc0),(CHARA_BUTTON_TAG *)local_190);
      }
      else {
        *puVar5 = (ulong)((unsigned char *)local_190)[0];
        *(ulong **)(((unsigned char *)self) + 200) = puVar5 + 1;
      }
      iVar20 = iVar20 + 1;
      iVar3 = 0;
      if (local_1c4 == 1) {
        iVar17 = iVar17 + 1;
      }
      else {
        iVar3 = local_1c4 + 1;
      }
      local_1c4 = iVar3;
    }
    iVar18 = iVar18 + 1;
  } while (iVar18 != 4);
  uVar24 = 0xffffffffffffffeb;
  pfVar19 = (float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + 0x14);
  do {
    uVar10 = (int)uVar24 + 0x18;
                    /* try { // try from 00479b40 to 00479b4b has its CatchHandler @ 0047a0c4 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
    if (local_b7 == '\x01') {
      pCVar21 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00479b70 to 00479d1f has its CatchHandler @ 0047a0dc */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xe0));
      local_1a0 = CSprSSBP_CreateSSAE(pCVar21,"camp_btn_chara05",0x2788,pNVar11);
      puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xa8));
      uStack_198 = uVar10;
      if (puVar4 == *(undefined8 **)(((unsigned char *)self) + 0xb0)) {
        lift_vector_push_back<CMenuCampGod::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_1a0)
        ;
        puVar14 = (undefined8 *)(*(undefined8 **)pCVar1);
      }
      else {
        puVar14 = (undefined8 *)(puVar4 + 2);
        puVar4[1] = (undefined8)(CONCAT44(uStack_194,uVar10));
        *puVar4 = (undefined8)(local_1a0);
        *(undefined8 **)pCVar1 = puVar14;
      }
      uVar15 = (ulong)iVar20;
      if ((ulong)((long)puVar14 - *(long *)this_01 >> 4) <= uVar15) {
                    /* try { // try from 00479f58 to 00479fcf has its CatchHandler @ 0047a050 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      lVar23 = uVar15 * 0x10;
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"01_wait",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"02_tap",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"03_none",0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)(*(long *)this_01 + lVar23),-0x120,-0x4c,0x120,0x4c);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(*(long *)this_01 + lVar23),1,false);
      lVar13 = *(long *)this_01;
      uVar16 = *(long *)pCVar1 - lVar13 >> 4;
      if (uVar16 <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      if (*(char *)(*(long *)(lVar13 + lVar23) + 5) != '\0') {
        *(undefined1 *)(*(long *)(lVar13 + lVar23) + 6) = 1;
        lVar13 = *(long *)this_01;
        uVar16 = *(long *)pCVar1 - lVar13 >> 4;
      }
      if (uVar16 <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar22 = *(undefined8 *)(lVar13 + lVar23);
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      CSprSSBP_StInfoSSAE_SetString((int)uVar22,(char *)0x0,uVar12);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionY(*(FLabel **)(*(long *)(*(long *)this_01 + lVar23) + 0x8d8),4.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar23);
                    /* try { // try from 00479d40 to 00479d63 has its CatchHandler @ 0047a0d0 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      FUN_0047b4b8(acStack_a0);
      lift_string_lift_string(((lift_string *)frame_1b8),acStack_a0);
      pvVar2 = (void *)((ulong)((lift_string *)frame_1b8) | 1);
      if (((byte)((unsigned char *)frame_1b8)[0] & 1) != 0) {
        pvVar2 = (*((void **)((char *)frame_1b8 + 0x10)));
      }
                    /* try { // try from 00479d78 to 00479d83 has its CatchHandler @ 0047a08c */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x1,pvVar2);
      if (((byte)((unsigned char *)frame_1b8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_1b8 + 0x10))));
      }
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      uVar12 = *(undefined8 *)(*(long *)this_01 + lVar23);
                    /* try { // try from 00479db4 to 00479dd3 has its CatchHandler @ 0047a0d4 */
      CampDataBaseManager_GetHeroAptitude(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
      FUN_0047b4b8(acStack_a0);
      lift_string_lift_string
                ((lift_string *)
                 local_190,acStack_a0);
      pvVar2 = (void *)((ulong)local_190 | 1);
      if (((ulong)((unsigned char *)local_190)[0] & 1) != 0) {
        pvVar2 = local_180;
      }
                    /* try { // try from 00479de8 to 00479df3 has its CatchHandler @ 0047a0a0 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar12,(char *)0x2,pvVar2);
      if (((ulong)((unsigned char *)local_190)[0] & 1) != 0) {
        lift_delete(local_180);
      }
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 00479e20 to 00479ef7 has its CatchHandler @ 0047a0dc */
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar23) + 0x928),14.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)this_01 + lVar23) + 0x978),14.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(*(long *)this_01 + lVar23),(float)local_1c4 * 586.0 + 347.0,
                 (float)iVar17 * 166.0 + 251.0);
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(*(long *)this_01 + lVar23),*(int *)(((unsigned char *)self) + 0x60));
      if ((ulong)(*(long *)pCVar1 - *(long *)this_01 >> 4) <= uVar15) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(*(long *)this_01 + lVar23),"camp_btn_chara",pfVar19[-1],*pfVar19);
      if (local_1c4 == 1) {
        iVar17 = iVar17 + 1;
      }
      iVar18 = 0;
      if (local_1c4 != 1) {
        iVar18 = local_1c4 + 1;
      }
      iVar20 = iVar20 + 1;
      local_1c4 = iVar18;
    }
    bVar8 = 0xfffffffffffffffe < uVar24;
    uVar24 = uVar24 + 1;
    pfVar19 = (float *)(pfVar19 + 2);
    if (bVar8) {
                    /* try { // try from 00479efc to 00479f03 has its CatchHandler @ 0047a068 */
      CMenuCampGod_UpdateScreen(self);
      *(undefined4 *)(((unsigned char *)self) + 0xf0) = 0xffffffff;
      *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar6 + 0x28) != local_90) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampGod_CMenuCampGod(0x379400UL, (void *)static_cast<void (*)(CMenuCampGod *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampGod_CMenuCampGod));
