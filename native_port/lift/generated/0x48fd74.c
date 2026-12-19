#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_00491670(...);
// CMenuCampParty @ 0x48fd74

/* CMenuCampParty_CMenuCampParty(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampParty_CMenuCampParty(CMenuCampParty *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  bool bVar1;
  CMenuCampParty *pCVar2;
  ulong uVar3;
  void *pvVar4;
  char *pcVar5;
  undefined8 *puVar6;
  long lVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined4 uVar10;
  int iVar11;
  StInfoSSAE *pSVar12;
  undefined8 uVar13;
  uint uVar14;
  int iVar15;
  long lVar16;
  int iVar17;
  CVPDataBase *pCVar18;
  CSSBPManager *this_00;
  int iVar19;
  float fVar20;
    alignas(8) unsigned char frame_2a8[0x18];
  StInfoSSAE *local_290;
  undefined8 *local_288;
  undefined8 *local_280;
  undefined8 *local_278;
  int local_270;
  int iStack_26c;
  int local_268;
    alignas(8) unsigned char frame_260[0x18];
  StInfoSSAE *local_170 [21];
  uint local_c4;
  uint local_c0;
  ushort local_9a;
  char acStack_80 [16];
  long local_70;
  
  lVar7 = tpidr_el0;
  local_70 = *(long *)(lVar7 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar8 = (decltype(puVar8))lift_load(&PTR_vtable_00bc35c8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x154) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x150) = 0xffffffff;
  *(undefined **)self = puVar8 + 0x10;
  puVar8 = (decltype(puVar8))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar18 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar18 == (CVPDataBase *)0x0) {
                    /* try { // try from 0048fde8 to 0048fdef has its CatchHandler @ 00490868 */
    pCVar18 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0048fdf4 to 0048fdf7 has its CatchHandler @ 004907dc */
    CVPDataBase_CVPDataBase(pCVar18);
    *(CVPDataBase **)puVar8 = pCVar18;
  }
                    /* try { // try from 0048fdfc to 0048fe37 has its CatchHandler @ 00490868 */
  CVPDataBase_setIsSkipCampBattleVoice(pCVar18,false);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x23;
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Party");
  puVar9 = (decltype(puVar9))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0048fe3c to 0048fe3f has its CatchHandler @ 004907d8 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar9 = this_00;
  }
                    /* try { // try from 0048fe44 to 0048fe8f has its CatchHandler @ 00490868 */
  uVar10 = (decltype(uVar10))CSSBPManager_CreateGroup(this_00);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar10;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampPartyPosTbl_00bc3940, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),0x15,(void *)0x0,(StAutoBindOption *)0x0);
  lVar16 = 0;
  pCVar2 = (CMenuCampParty *)(((unsigned char *)self) + 0x78);
  pSVar12 = (StInfoSSAE *)(*(StInfoSSAE **)pCVar2);
  while( true ) {
    if (pSVar12 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0048feb8 to 0048fec7 has its CatchHandler @ 0049086c */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar12,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)pCVar2) + lVar16),0x2711);
    }
    lVar16 = lVar16 + 8;
    if (lVar16 == 0xa8) break;
    pSVar12 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)pCVar2) + lVar16));
  }
                    /* try { // try from 0048fed0 to 0048ffc3 has its CatchHandler @ 00490868 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x10001);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x10001);
  pSVar12 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x120) = pSVar12;
  fVar20 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar12,fVar20,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x120) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),0x2788);
  *(long *)(((unsigned char *)self) + 0x128) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xf0),(char *)0x0,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes5_00bc0040, 0, 8));
  lVar16 = 0;
  do {
    iVar15 = (int)lVar16;
                    /* try { // try from 0049000c to 00490027 has its CatchHandler @ 0049089c */
    iVar11 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar15);
    pCVar18 = (CVPDataBase *)(*(CVPDataBase **)puVar8);
    if (pCVar18 == (CVPDataBase *)0x0) {
      pCVar18 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049002c to 0049002f has its CatchHandler @ 004907f4 */
      CVPDataBase_CVPDataBase(pCVar18);
      *(CVPDataBase **)puVar8 = pCVar18;
    }
                    /* try { // try from 00490034 to 00490047 has its CatchHandler @ 0049089c */
    CVPDataBase_addCampChangePosData(pCVar18,iVar15,iVar11,-1);
    local_288 = (undefined8 *)0x0;
    local_280 = (undefined8 *)0x0;
    local_278 = (undefined8 *)0x0;
    if (iVar11 == 0) {
      local_290 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar16 * 8 + 0x100));
      iStack_26c = -1;
      *(undefined2 *)(((unsigned char *)local_290) + 5) = 0x101;
                    /* try { // try from 0049016c to 004901b3 has its CatchHandler @ 00490874 */
      CSprSSBP_StInfoSSAE_SetPrio(local_290,0x2788);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_290,1,false);
      local_270 = -1;
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + lVar16 * 8 + 0xd0),false);
      *(undefined1 *)(*(long *)(((unsigned char *)self) + lVar16 * 8 + 0xd0) + 5) = 0;
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + lVar16 * 8 + 0xb0),false);
    }
    else {
      local_290 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar16 * 8 + 0xd0));
      iStack_26c = iVar11;
                    /* try { // try from 00490068 to 0049008b has its CatchHandler @ 0049087c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      FUN_00491670(acStack_80);
      lift_string_lift_string(((lift_string *)frame_2a8),acStack_80);
                    /* try { // try from 0049008c to 0049009f has its CatchHandler @ 004908a4 */
      lift_string_append(((lift_string *)frame_2a8),"/",1);
                    /* try { // try from 004900a4 to 004900c7 has its CatchHandler @ 00490878 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      FUN_00491670(acStack_80);
      lift_string_lift_string(((lift_string *)frame_260),acStack_80);
      uVar3 = (ulong)((byte)((unsigned char *)frame_260)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_260) | 1);
      if (((byte)((unsigned char *)frame_260)[0] & 1) != 0) {
        uVar3 = (*((ulong *)((char *)frame_260 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_260 + 0x10)));
      }
                    /* try { // try from 004900e0 to 004900e7 has its CatchHandler @ 00490828 */
      lift_string_append(((lift_string *)frame_2a8),pcVar5,uVar3);
      if (((byte)((unsigned char *)frame_260)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_260 + 0x10))));
      }
      pvVar4 = (void *)((ulong)((lift_string *)frame_2a8) | 1);
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        pvVar4 = (*((void **)((char *)frame_2a8 + 0x10)));
      }
                    /* try { // try from 0049010c to 00490113 has its CatchHandler @ 004908a4 */
      CSprSSBP_StInfoSSAE_SetString((int)local_290,(char *)0x2,pvVar4);
                    /* try { // try from 00490118 to 00490123 has its CatchHandler @ 0049085c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if (local_c4 == 0) {
                    /* try { // try from 004901b8 to 0049020b has its CatchHandler @ 004908a4 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_290,4,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_290,3,false);
        FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x978),1,0xa7,0x1e,0x1b);
        FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
                    /* try { // try from 00490130 to 0049014b has its CatchHandler @ 004908a4 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_290,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_290,0,false);
      }
                    /* try { // try from 00490210 to 0049021b has its CatchHandler @ 00490860 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      uVar14 = local_c0;
                    /* try { // try from 00490224 to 0049022f has its CatchHandler @ 00490864 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if ((*((int *)((char *)frame_260 + 0x4))) < (int)uVar14) {
                    /* try { // try from 00490240 to 0049024b has its CatchHandler @ 004907f0 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
        iVar19 = 1;
        uVar14 = local_c4;
        if (9 < (int)local_c4) {
          do {
            iVar19 = iVar19 + 1;
            bVar1 = 99 < uVar14;
            uVar14 = uVar14 / 10;
          } while (bVar1);
        }
                    /* try { // try from 00490274 to 0049027f has its CatchHandler @ 004907ec */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
        iVar17 = 1;
        uVar14 = local_c0;
        if (9 < (int)local_c0) {
          do {
            iVar17 = iVar17 + 1;
            bVar1 = 99 < uVar14;
            uVar14 = uVar14 / 10;
          } while (bVar1);
        }
        iVar19 = iVar19 + 2;
        do {
                    /* try { // try from 004902b0 to 004902df has its CatchHandler @ 004908a8 */
          FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x978),iVar19,5,0x65,6);
          FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x978),iVar19,0x8b,0xcc,0x8b);
          iVar17 = iVar17 + -1;
          iVar19 = iVar19 + 1;
        } while (iVar17 != 0);
      }
      *(undefined2 *)(((unsigned char *)local_290) + 5) = 0x101;
                    /* try { // try from 004902fc to 00490323 has its CatchHandler @ 004908a4 */
      CSprSSBP_StInfoSSAE_SetPrio(local_290,0x2788);
      pSVar12 = (StInfoSSAE *)(local_290);
      uVar13 = (decltype(uVar13))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar12,(char *)0x0,uVar13);
      pSVar12 = (StInfoSSAE *)(local_290);
                    /* try { // try from 0049032c to 0049034f has its CatchHandler @ 00490870 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      FUN_00491670(acStack_80);
      lift_string_lift_string(((lift_string *)frame_260),acStack_80);
      pcVar5 = (char *)((ulong)((lift_string *)frame_260) | 1);
      if (((byte)((unsigned char *)frame_260)[0] & 1) != 0) {
        pcVar5 = (*((char **)((char *)frame_260 + 0x10)));
      }
                    /* try { // try from 00490360 to 0049036b has its CatchHandler @ 00490804 */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar12,(char *)0x1,pcVar5);
      if (((byte)((unsigned char *)frame_260)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_260 + 0x10))));
      }
                    /* try { // try from 0049039c to 004903a7 has its CatchHandler @ 004908a4 */
      CSprSSBP_StInfoSSAE_SetOffsetUV(local_290,"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar11 * 2 + -2) * 4),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar11 * 2 + -1) * 4));
      local_270 = -1;
                    /* try { // try from 004903b4 to 004903bf has its CatchHandler @ 00490808 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if ((local_9a >> 4 & 1) != 0) {
                    /* try { // try from 004903d0 to 0049046f has its CatchHandler @ 00490894 */
        ((unsigned char *)local_170)[0] = (StInfoSSAE *)
                       CSprSSBP_CreateSSAE(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8),"camp_icon_fx",0,
                                  (Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_170)[0],"curse",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_170)[0],*(float *)(((unsigned char *)local_290) + 0x48),*(float *)(((unsigned char *)local_290) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_170)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_170)[0],0x278a);
        if (local_270 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_170)[0],false);
          local_270 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_170)[0],false);
        }
        if (local_280 == local_278) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_288,local_170);
        }
        else {
          *local_280 = (undefined8)(((unsigned char *)local_170)[0]);
          local_280 = (undefined8 *)(local_280 + 1);
        }
      }
                    /* try { // try from 00490474 to 0049047f has its CatchHandler @ 00490800 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if ((local_9a >> 2 & 1) != 0) {
                    /* try { // try from 00490490 to 0049052f has its CatchHandler @ 00490890 */
        ((unsigned char *)local_170)[0] = (StInfoSSAE *)
                       CSprSSBP_CreateSSAE(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8),"camp_icon_fx",0,
                                  (Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_170)[0],"paralysis",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_170)[0],*(float *)(((unsigned char *)local_290) + 0x48),*(float *)(((unsigned char *)local_290) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_170)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_170)[0],0x278a);
        if (local_270 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_170)[0],false);
          local_270 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_170)[0],false);
        }
        if (local_280 == local_278) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_288,local_170);
        }
        else {
          *local_280 = (undefined8)(((unsigned char *)local_170)[0]);
          local_280 = (undefined8 *)(local_280 + 1);
        }
      }
                    /* try { // try from 00490534 to 0049053f has its CatchHandler @ 00490824 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if ((local_9a >> 1 & 1) != 0) {
                    /* try { // try from 00490550 to 004905ef has its CatchHandler @ 00490898 */
        ((unsigned char *)local_170)[0] = (StInfoSSAE *)
                       CSprSSBP_CreateSSAE(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8),"camp_icon_fx",0,
                                  (Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_170)[0],"poison",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_170)[0],*(float *)(((unsigned char *)local_290) + 0x48),*(float *)(((unsigned char *)local_290) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_170)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_170)[0],0x278a);
        if (local_270 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_170)[0],false);
          local_270 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_170)[0],false);
        }
        if (local_280 == local_278) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_288,local_170);
        }
        else {
          *local_280 = (undefined8)(((unsigned char *)local_170)[0]);
          local_280 = (undefined8 *)(local_280 + 1);
        }
      }
                    /* try { // try from 004905f4 to 004905ff has its CatchHandler @ 0049080c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
      if ((local_9a >> 3 & 1) != 0) {
                    /* try { // try from 00490610 to 004906af has its CatchHandler @ 0049088c */
        ((unsigned char *)local_170)[0] = (StInfoSSAE *)
                       CSprSSBP_CreateSSAE(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8),"camp_icon_fx",0,
                                  (Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_170)[0],"stone",0);
        CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_170)[0],*(float *)(((unsigned char *)local_290) + 0x48),*(float *)(((unsigned char *)local_290) + 0x4c));
        CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_170)[0],*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(((unsigned char *)local_170)[0],0x278a);
        if (local_270 == -1) {
          CSprSSBP_StInfoSSAE_Play(((unsigned char *)local_170)[0],false);
          local_270 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(((unsigned char *)local_170)[0],false);
        }
        if (local_280 == local_278) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_288,local_170);
        }
        else {
          *local_280 = (undefined8)(((unsigned char *)local_170)[0]);
          local_280 = (undefined8 *)(local_280 + 1);
        }
      }
                    /* try { // try from 004906b8 to 004906bf has its CatchHandler @ 004908a4 */
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + lVar16 * 8 + 0x100),false);
      *(undefined1 *)(*(long *)(((unsigned char *)self) + lVar16 * 8 + 0x100) + 5) = 0;
      if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2a8 + 0x10))));
      }
    }
    if (iVar15 == 1) {
      iVar15 = 2;
    }
    else if (iVar15 == 2) {
      iVar15 = 1;
    }
    puVar6 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x138));
    local_268 = iVar15;
    if (puVar6 == *(undefined8 **)(((unsigned char *)self) + 0x140)) {
                    /* try { // try from 00490748 to 00490753 has its CatchHandler @ 00490874 */
      lift_vector_push_back<CMenuCampParty::CHARA_BUTTON>((void
                  *)(((unsigned char *)self) + 0x130),(CHARA_BUTTON *)&local_290);
    }
    else {
      *puVar6 = (undefined8)(local_290);
                    /* try { // try from 0049071c to 00490723 has its CatchHandler @ 00490810 */
      std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
      vector((void *)
             (puVar6 + 1),(void *)&local_288);
      *(int *)(puVar6 + 5) = local_268;
      puVar6[4] = (undefined8)(CONCAT44(iStack_26c,local_270));
      *(undefined8 **)(((unsigned char *)self) + 0x138) = puVar6 + 6;
    }
    if (local_288 != (undefined8 *)0x0) {
      local_280 = (undefined8 *)(local_288);
      lift_delete(local_288);
    }
    lVar16 = lVar16 + 1;
  } while (lVar16 != 4);
  pCVar18 = (CVPDataBase *)(*(CVPDataBase **)puVar8);
  if (pCVar18 == (CVPDataBase *)0x0) {
                    /* try { // try from 00490774 to 0049077b has its CatchHandler @ 004907e8 */
    pCVar18 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00490780 to 00490783 has its CatchHandler @ 004907d4 */
    CVPDataBase_CVPDataBase(pCVar18);
    *(CVPDataBase **)puVar8 = pCVar18;
  }
                    /* try { // try from 00490788 to 00490797 has its CatchHandler @ 004907e8 */
  CVPDataBase_setShowCampDotChara(pCVar18,true);
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar7 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampParty_CMenuCampParty(0x38fd74UL, (void *)static_cast<void (*)(CMenuCampParty *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampParty_CMenuCampParty));
