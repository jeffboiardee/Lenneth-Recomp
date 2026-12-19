#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0047d9cc(...);
// CMenuCampPartyChange @ 0x47b750

/* CMenuCampPartyChange_CMenuCampPartyChange(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampPartyChange_CMenuCampPartyChange(CMenuCampPartyChange *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  bool bVar1;
  undefined *puVar2;
  CMenuCampPartyChange *pCVar3;
  long lVar4;
  ulong uVar5;
  void *pvVar6;
  undefined8 *puVar7;
  long lVar8;
  undefined4 uVar9;
  int iVar10;
  ScrollModule *this_00;
  Node *pNVar11;
  undefined8 uVar12;
  uint uVar13;
  void
  *this_01;
  int iVar14;
  StInfoSSAE *pSVar15;
  CSprSSBP *pCVar16;
  int iVar17;
  CSSBPManager *this_02;
  char *pcVar18;
  long lVar19;
  uint uVar20;
  int iVar21;
  float fVar22;
  float fVar23;
    alignas(8) unsigned char frame_2b8[0x18];
  StInfoSSAE *local_2a0;
  undefined8 *local_298;
  undefined8 *local_290;
  undefined8 *local_288;
  int local_280;
  int iStack_27c;
  StInfoSSAE *local_278;
    alignas(8) unsigned char frame_270[0x18];
  StInfoSSAE *local_180 [21];
  uint local_d4;
  uint local_d0;
  ushort local_aa;
  char local_a7;
  char acStack_90 [16];
  long local_80;
  
  lVar8 = tpidr_el0;
  local_80 = *(long *)(lVar8 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar2 = (*(unsigned char **)&PTR_vtable_00bc1cd8) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined **)self = puVar2;
  this_01 = (void
             *)(((unsigned char *)self) + 0xb0);
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)this_01 = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe8) = 0xffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0xffffffffffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x24;
                    /* try { // try from 0047b7d4 to 0047b7ef has its CatchHandler @ 0047cbec */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Party_Change");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 0047b7f4 to 0047b827 has its CatchHandler @ 0047cb88 */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x271a,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xf0) = this_00;
                    /* try { // try from 0047b82c to 0047b853 has its CatchHandler @ 0047cbec */
  ScrollModule_addScrollBar(this_00,0x271a,0.0);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0047b858 to 0047b85b has its CatchHandler @ 0047cb70 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar2 = this_02;
  }
                    /* try { // try from 0047b860 to 0047b89f has its CatchHandler @ 0047cbec */
  uVar9 = (decltype(uVar9))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampPartyChangePosTbl_00bc3e98, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),5,*(void **)(((unsigned char *)self) + 0xf0),(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0047b8ac to 0047b92b has its CatchHandler @ 0047cbb4 */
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
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  }
                    /* try { // try from 0047b930 to 0047b9ab has its CatchHandler @ 0047cbec */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x90),(char *)0x0,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes5_00bc0040, 0, 8));
  pSVar15 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
  uVar9 = *(undefined4 *)(((unsigned char *)param_1) + 0x1a8);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xa0) = pSVar15;
  *(undefined4 *)(((unsigned char *)self) + 0xe4) = uVar9;
  fVar22 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar15,fVar22,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xa8) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
                    /* try { // try from 0047b9b4 to 0047ba07 has its CatchHandler @ 0047cb94 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  iVar21 = *(int *)(((unsigned char *)self) + 0xe0);
  if (iVar21 == -1) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) = 0;
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),false);
  }
  else {
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),1,false);
    ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),*(StInfoSSAE **)(((unsigned char *)self) + 0xa8));
  }
  uVar20 = (uint)(iVar21 != -1);
  lVar19 = 0;
  iVar21 = 0;
  pCVar3 = (CMenuCampPartyChange *)(((unsigned char *)self) + 0x68);
  do {
                    /* try { // try from 0047ba58 to 0047ba5f has its CatchHandler @ 0047cc4c */
    iVar10 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)pCVar3,(int)lVar19);
    if ((iVar10 != 0) && (iVar10 != *(int *)(((unsigned char *)self) + 0xe0))) {
      pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 0047ba80 to 0047bb3f has its CatchHandler @ 0047cc70 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
      local_278 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_pt",0x2789,pNVar11);
      CSprSSBP_StInfoSSAE_AddAnime(local_278,"pt",0);
      CSprSSBP_StInfoSSAE_SetGroup(local_278,*(int *)(((unsigned char *)self) + 0x60));
      fVar22 = (float)(int)uVar20 * 585.0 + 347.0;
      fVar23 = (float)iVar21 * 171.0 + 251.0;
      CSprSSBP_StInfoSSAE_SetPos(local_278,fVar22,fVar23);
      puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xd0));
      if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0xd8)) {
        lift_vector_push_back<CMenuCampPartyChange::CHARA_BUTTON_TAG>((void
                    *)(((unsigned char *)self) + 200),(CHARA_BUTTON_TAG *)&local_278);
      }
      else {
        *puVar7 = (undefined8)(local_278);
        *(undefined8 **)(((unsigned char *)self) + 0xd0) = puVar7 + 1;
      }
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),local_278);
      local_298 = (undefined8 *)0x0;
      local_290 = (undefined8 *)0x0;
      local_288 = (undefined8 *)0x0;
      pcVar18 = (char *)(*(char **)((*(unsigned char **)&PTR_ptCharaIconNames_00bc2948) + lVar19 * 8));
      pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 0047bb60 to 0047bbdf has its CatchHandler @ 0047cc88 */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
      local_2a0 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,pcVar18,0x2788,pNVar11);
      iStack_27c = iVar10;
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"03_none",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"04_wait_dead",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"05_tap_dead",0);
                    /* try { // try from 0047bbe4 to 0047bc07 has its CatchHandler @ 0047cc44 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_2b8),acStack_90);
                    /* try { // try from 0047bc08 to 0047bc1b has its CatchHandler @ 0047cc9c */
      lift_string_append(((lift_string *)frame_2b8),"/",1);
                    /* try { // try from 0047bc20 to 0047bc43 has its CatchHandler @ 0047cc40 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_270),acStack_90);
      pcVar18 = (char *)((ulong)((lift_string *)frame_270) | 1);
      uVar5 = (ulong)((byte)((unsigned char *)frame_270)[0] >> 1);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        pcVar18 = (*((char **)((char *)frame_270 + 0x10)));
        uVar5 = (*((ulong *)((char *)frame_270 + 0x8)));
      }
                    /* try { // try from 0047bc60 to 0047bc67 has its CatchHandler @ 0047cbe4 */
      lift_string_append(((lift_string *)frame_2b8),pcVar18,uVar5);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_270 + 0x10))));
      }
      pvVar6 = (void *)((ulong)((lift_string *)frame_2b8) | 1);
      if (((byte)((unsigned char *)frame_2b8)[0] & 1) != 0) {
        pvVar6 = (*((void **)((char *)frame_2b8 + 0x10)));
      }
                    /* try { // try from 0047bc8c to 0047bc93 has its CatchHandler @ 0047cc9c */
      CSprSSBP_StInfoSSAE_SetString((int)local_2a0,(char *)0x2,pvVar6);
                    /* try { // try from 0047bc98 to 0047bca3 has its CatchHandler @ 0047cbe0 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if (local_d4 == 0) {
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2a0,4,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2a0,3,false);
        FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),1,0xa7,0x1e,0x1b);
        FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
                    /* try { // try from 0047bcb0 to 0047bd23 has its CatchHandler @ 0047cc9c */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2a0,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2a0,0,false);
      }
                    /* try { // try from 0047bd28 to 0047bd33 has its CatchHandler @ 0047cbdc */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      uVar13 = local_d0;
                    /* try { // try from 0047bd3c to 0047bd47 has its CatchHandler @ 0047cbe8 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((*((int *)((char *)frame_270 + 0x4))) < (int)uVar13) {
                    /* try { // try from 0047bd58 to 0047bd63 has its CatchHandler @ 0047cb9c */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
        iVar17 = 1;
        uVar13 = local_d4;
        if (9 < (int)local_d4) {
          do {
            iVar17 = iVar17 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
                    /* try { // try from 0047bd8c to 0047bd97 has its CatchHandler @ 0047cb98 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
        iVar14 = 1;
        uVar13 = local_d0;
        if (9 < (int)local_d0) {
          do {
            iVar14 = iVar14 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
        iVar17 = iVar17 + 2;
        do {
                    /* try { // try from 0047bdc8 to 0047bdf7 has its CatchHandler @ 0047cca4 */
          FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),iVar17,5,0x65,6);
          FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),iVar17,0x8b,0xcc,0x8b);
          iVar14 = iVar14 + -1;
          iVar17 = iVar17 + 1;
        } while (iVar14 != 0);
      }
                    /* try { // try from 0047be08 to 0047be47 has its CatchHandler @ 0047cc9c */
      CSprSSBP_StInfoSSAE_BindTouch(local_2a0,-0x120,-0x4c,0x120,0x4c);
      pSVar15 = (StInfoSSAE *)(local_2a0);
      *(undefined2 *)(((unsigned char *)local_2a0) + 5) = 0x101;
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)pCVar3,iVar10);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar15,(char *)0x0,uVar12);
      pSVar15 = (StInfoSSAE *)(local_2a0);
                    /* try { // try from 0047be50 to 0047be73 has its CatchHandler @ 0047cc3c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_270),acStack_90);
      pcVar18 = (char *)((ulong)((lift_string *)frame_270) | 1);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        pcVar18 = (*((char **)((char *)frame_270 + 0x10)));
      }
                    /* try { // try from 0047be88 to 0047be93 has its CatchHandler @ 0047cbd8 */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar15,(char *)0x1,pcVar18);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_270 + 0x10))));
      }
                    /* try { // try from 0047bea8 to 0047bedf has its CatchHandler @ 0047cc9c */
      CSprSSBP_StInfoSSAE_SetPos(local_2a0,fVar22,fVar23);
      CSprSSBP_StInfoSSAE_SetOffsetUV(local_2a0,"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar10 * 2 + -2) * 4),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar10 * 2 + -1) * 4));
      local_280 = -1;
                    /* try { // try from 0047beec to 0047bef7 has its CatchHandler @ 0047cbd4 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 4 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047bf0c to 0047bfbf has its CatchHandler @ 0047cc5c */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"curse",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047bfc4 to 0047bfcf has its CatchHandler @ 0047cbd0 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 2 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047bfe4 to 0047c097 has its CatchHandler @ 0047cc58 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"paralysis",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c09c to 0047c0a7 has its CatchHandler @ 0047cbcc */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 1 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c0bc to 0047c16f has its CatchHandler @ 0047cc50 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"poison",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c174 to 0047c17f has its CatchHandler @ 0047cbc8 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 3 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c194 to 0047c247 has its CatchHandler @ 0047cc54 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"stone",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c250 to 0047c25f has its CatchHandler @ 0047cc9c */
      CSprSSBP_StInfoSSAE_SetGroup(local_2a0,*(int *)(((unsigned char *)self) + 0x60));
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),local_2a0);
      puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
                    /* try { // try from 0047c294 to 0047c29f has its CatchHandler @ 0047cc9c */
        lift_vector_push_back<CMenuCampPartyChange::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_2a0);
      }
      else {
        *puVar7 = (undefined8)(local_2a0);
                    /* try { // try from 0047c278 to 0047c27f has its CatchHandler @ 0047cba0 */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar7 + 1),(void *)&local_298);
        puVar7[4] = (undefined8)(CONCAT44(iStack_27c,local_280));
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar7 + 5;
      }
      if (uVar20 == 1) {
        iVar21 = iVar21 + 1;
        uVar20 = 0;
      }
      else {
        uVar20 = uVar20 + 1;
      }
      if (((byte)((unsigned char *)frame_2b8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2b8 + 0x10))));
      }
      if (local_298 != (undefined8 *)0x0) {
        local_290 = (undefined8 *)(local_298);
        lift_delete(local_298);
      }
    }
    lVar19 = lVar19 + 1;
  } while (lVar19 != 4);
  lVar19 = 0;
  do {
    lVar4 = lVar19 + 1;
    iVar10 = (int)lVar4;
                    /* try { // try from 0047c318 to 0047c323 has its CatchHandler @ 0047cc48 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
    if (local_a7 == '\x01') {
      local_298 = (undefined8 *)0x0;
      local_290 = (undefined8 *)0x0;
      local_288 = (undefined8 *)0x0;
      pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 0047c344 to 0047c3c7 has its CatchHandler @ 0047cc8c */
      pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
      local_2a0 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_btn_chara03",0x2788,pNVar11);
      iStack_27c = iVar10;
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"03_none",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"04_wait_dead",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2a0,"05_tap_dead",0);
                    /* try { // try from 0047c3cc to 0047c3ef has its CatchHandler @ 0047cc68 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_2b8),acStack_90);
                    /* try { // try from 0047c3f0 to 0047c403 has its CatchHandler @ 0047cca0 */
      lift_string_append(((lift_string *)frame_2b8),"/",1);
                    /* try { // try from 0047c408 to 0047c42b has its CatchHandler @ 0047cc64 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_270),acStack_90);
      uVar5 = (ulong)((byte)((unsigned char *)frame_270)[0] >> 1);
      pcVar18 = (char *)((ulong)((lift_string *)frame_270) | 1);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        uVar5 = (*((ulong *)((char *)frame_270 + 0x8)));
        pcVar18 = (*((char **)((char *)frame_270 + 0x10)));
      }
                    /* try { // try from 0047c444 to 0047c44b has its CatchHandler @ 0047cc0c */
      lift_string_append(((lift_string *)frame_2b8),pcVar18,uVar5);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_270 + 0x10))));
      }
      pvVar6 = (void *)((ulong)((lift_string *)frame_2b8) | 1);
      if (((byte)((unsigned char *)frame_2b8)[0] & 1) != 0) {
        pvVar6 = (*((void **)((char *)frame_2b8 + 0x10)));
      }
                    /* try { // try from 0047c470 to 0047c477 has its CatchHandler @ 0047cca0 */
      CSprSSBP_StInfoSSAE_SetString((int)local_2a0,(char *)0x2,pvVar6);
                    /* try { // try from 0047c47c to 0047c487 has its CatchHandler @ 0047cc34 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if (local_d4 == 0) {
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2a0,4,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2a0,3,false);
        FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),1,0xa7,0x1e,0x1b);
        FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
                    /* try { // try from 0047c494 to 0047c507 has its CatchHandler @ 0047cca0 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2a0,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2a0,0,false);
      }
                    /* try { // try from 0047c51c to 0047c527 has its CatchHandler @ 0047cc30 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      uVar13 = local_d0;
                    /* try { // try from 0047c534 to 0047c53f has its CatchHandler @ 0047cc38 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((*((int *)((char *)frame_270 + 0x4))) < (int)uVar13) {
                    /* try { // try from 0047c550 to 0047c55b has its CatchHandler @ 0047cbbc */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
        iVar17 = 1;
        uVar13 = local_d4;
        if (9 < (int)local_d4) {
          do {
            iVar17 = iVar17 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
                    /* try { // try from 0047c58c to 0047c597 has its CatchHandler @ 0047cbb8 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
        iVar14 = 1;
        uVar13 = local_d0;
        if (9 < (int)local_d0) {
          do {
            iVar14 = iVar14 + 1;
            bVar1 = 99 < uVar13;
            uVar13 = uVar13 / 10;
          } while (bVar1);
        }
        iVar17 = iVar17 + 2;
        do {
                    /* try { // try from 0047c5d0 to 0047c5ff has its CatchHandler @ 0047cca8 */
          FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),iVar17,5,0x65,6);
          FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2a0) + 0x978),iVar17,0x8b,0xcc,0x8b);
          iVar14 = iVar14 + -1;
          iVar17 = iVar17 + 1;
        } while (iVar14 != 0);
      }
                    /* try { // try from 0047c610 to 0047c663 has its CatchHandler @ 0047cca0 */
      CSprSSBP_StInfoSSAE_BindTouch(local_2a0,-0x120,-0x4c,0x120,0x4c);
      pSVar15 = (StInfoSSAE *)(local_2a0);
      *(undefined2 *)(((unsigned char *)local_2a0) + 5) = 0x101;
      uVar12 = (decltype(uVar12))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)pCVar3,iVar10);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar15,(char *)0x0,uVar12);
      pSVar15 = (StInfoSSAE *)(local_2a0);
                    /* try { // try from 0047c66c to 0047c68f has its CatchHandler @ 0047cc60 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      FUN_0047d9cc(acStack_90);
      lift_string_lift_string(((lift_string *)frame_270),acStack_90);
      pcVar18 = (char *)((ulong)((lift_string *)frame_270) | 1);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        pcVar18 = (*((char **)((char *)frame_270 + 0x10)));
      }
                    /* try { // try from 0047c6a0 to 0047c6ab has its CatchHandler @ 0047cc00 */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar15,(char *)0x1,pcVar18);
      if (((byte)((unsigned char *)frame_270)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_270 + 0x10))));
      }
                    /* try { // try from 0047c700 to 0047c73f has its CatchHandler @ 0047cca0 */
      CSprSSBP_StInfoSSAE_SetPos(local_2a0,(float)(int)uVar20 * 585.0 + 347.0,(float)iVar21 * 171.0 + 251.0);
      CSprSSBP_StInfoSSAE_SetGroup(local_2a0,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetOffsetUV(local_2a0,"camp_btn_chara",*(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + lVar19 * 8),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (lVar19 << 3 | 4)));
      local_280 = -1;
                    /* try { // try from 0047c74c to 0047c757 has its CatchHandler @ 0047cc08 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 4 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c770 to 0047c81f has its CatchHandler @ 0047cc7c */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"curse",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c824 to 0047c82f has its CatchHandler @ 0047cbfc */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 2 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c844 to 0047c8f3 has its CatchHandler @ 0047cc80 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"paralysis",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c8f8 to 0047c903 has its CatchHandler @ 0047cc04 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 1 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c918 to 0047c9c7 has its CatchHandler @ 0047cc84 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"poison",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047c9cc to 0047c9d7 has its CatchHandler @ 0047cbf8 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)pCVar3,iVar10);
      if ((local_aa >> 3 & 1) != 0) {
        pCVar16 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047c9ec to 0047ca9b has its CatchHandler @ 0047cc78 */
        pNVar11 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        ((unsigned char *)local_180)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar16,"camp_icon_fx",0x278a,pNVar11);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_180)[0],"stone",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_180)[0],*(float *)(((unsigned char *)local_2a0) + 0x48),*(float *)(((unsigned char *)local_2a0) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_180)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_180)[0],0x278a);
        if (local_280 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_180)[0],false);
          local_280 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_180)[0],false);
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),((unsigned char *)local_180)[0]);
        if (local_290 == local_288) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_298,local_180);
        }
        else {
          *local_290 = (undefined8)(((unsigned char *)local_180)[0]);
          local_290 = (undefined8 *)(local_290 + 1);
        }
      }
                    /* try { // try from 0047caa4 to 0047caa7 has its CatchHandler @ 0047cca0 */
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),local_2a0);
      puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
                    /* try { // try from 0047cae0 to 0047caeb has its CatchHandler @ 0047cca0 */
        lift_vector_push_back<CMenuCampPartyChange::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_2a0);
      }
      else {
        *puVar7 = (undefined8)(local_2a0);
                    /* try { // try from 0047cac4 to 0047cacb has its CatchHandler @ 0047cbc0 */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar7 + 1),(void *)&local_298);
        puVar7[4] = (undefined8)(CONCAT44(iStack_27c,local_280));
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar7 + 5;
      }
      if (uVar20 == 1) {
        iVar21 = iVar21 + 1;
        uVar20 = 0;
      }
      else {
        uVar20 = uVar20 + 1;
      }
      if (((byte)((unsigned char *)frame_2b8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2b8 + 0x10))));
      }
      if (local_298 != (undefined8 *)0x0) {
        local_290 = (undefined8 *)(local_298);
        lift_delete(local_298);
      }
    }
    lVar19 = lVar4;
  } while (lVar4 != 0x19);
                    /* try { // try from 0047cb24 to 0047cb2b has its CatchHandler @ 0047cb84 */
  ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 0xf0),0x10);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar8 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampPartyChange_CMenuCampPartyChange(0x37b750UL, (void *)static_cast<void (*)(CMenuCampPartyChange *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampPartyChange_CMenuCampPartyChange));
