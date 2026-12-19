#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" void FUN_0049d9c8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0049d9c8");
// CreateCharaButton @ 0x49abe4

/* CMenuCampMain_CreateCharaButton() */

void __thiscall CMenuCampMain_CreateCharaButton(CMenuCampMain *self)

{
  bool bVar1;
  void *pvVar2;
  char *pcVar3;
  long lVar4;
  undefined *puVar5;
  StInfoSSAE *pSVar6;
  int iVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  undefined8 extraout_x1;
  undefined8 extraout_x1_00;
  undefined8 extraout_x1_01;
  undefined8 extraout_x1_02;
  undefined8 extraout_x1_03;
  uint uVar10;
  long lVar11;
  ulong uVar12;
  CVPDataBase *pCVar13;
  long lVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  char *pcVar19;
  float fVar20;
  float fVar21;
    alignas(8) unsigned char frame_2c8[0x18];
  StInfoSSAE *local_2b0;
  StInfoSSAE *pSStack_2a8;
  undefined8 *local_2a0;
  undefined8 *local_298;
  undefined8 *local_290;
  int local_288;
  int iStack_284;
    alignas(8) unsigned char frame_280[0x18];
  StInfoSSAE *local_190;
  StInfoSSAE *pSStack_188;
  undefined4 local_180;
  undefined4 uStack_17c;
  undefined8 *local_178;
  undefined8 local_170;
  undefined8 local_168;
  uint local_e4;
  uint local_e0;
  undefined4 local_c4;
  ushort local_ba;
  char acStack_a0 [16];
  long local_90;
  
  lVar4 = tpidr_el0;
  local_90 = *(long *)(lVar4 + 0x28);
  lVar14 = 0;
  iVar18 = 0;
  pcVar19 = (char *)((ulong)((lift_string *)frame_280) | 1);
  iVar17 = 0;
  do {
    iVar7 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),(int)lVar14);
    if (iVar7 == 0) {
      local_180 = 0;
      uStack_17c = 0;
      local_178 = (undefined8 *)0x0;
      local_170 = 0;
      local_168 = 0xffffffffffffffff;
                    /* try { // try from 0049aeb0 to 0049af9b has its CatchHandler @ 0049b880 */
      local_190 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_btn_chara_empty",0,(Node *)0x0);
      CSprSSBP_StInfoSSAE_AddAnime(local_190,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_190,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_190,"03_none",0);
      CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_BindTouch(local_190,-0x120,-0x4c,0x120,0x4c);
      CSprSSBP_StInfoSSAE_SetPos(local_190,(float)iVar17 * 605.0 + 338.0,(float)iVar18 * 166.0 + 186.0);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_190,1,false);
      *(undefined2 *)(((unsigned char *)local_190) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetPrio(local_190,0x2788);
      pSStack_188 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar14 * 8 + 0x78));
      CSprSSBP_StInfoSSAE_SetPrio(pSStack_188,0x2789);
      puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x188));
      if (puVar8 == *(undefined8 **)(((unsigned char *)self) + 400)) {
                    /* try { // try from 0049b348 to 0049b353 has its CatchHandler @ 0049b880 */
        lift_vector_push_back<CMenuCampMain::CHARA_BUTTON>((void
                    *)(((unsigned char *)self) + 0x180),(CHARA_BUTTON *)&local_190);
        puVar8 = (undefined8 *)CONCAT44(uStack_17c,local_180);
      }
      else {
        puVar8[1] = (undefined8)(pSStack_188);
        *puVar8 = (undefined8)(local_190);
                    /* try { // try from 0049afb4 to 0049afbb has its CatchHandler @ 0049b7d0 */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar8 + 2),(void *)&local_180);
        puVar8[5] = (undefined8)(local_168);
        *(undefined8 **)(((unsigned char *)self) + 0x188) = puVar8 + 6;
        puVar8 = (undefined8 *)CONCAT44(uStack_17c,local_180);
      }
      if (puVar8 != (undefined8 *)0x0) {
        local_178 = (undefined8 *)(puVar8);
        goto LAB_0049ac6c;
      }
    }
    else {
      local_2a0 = (undefined8 *)0x0;
      local_298 = (undefined8 *)0x0;
      local_290 = (undefined8 *)0x0;
      iStack_284 = -1;
      local_288 = iVar7;
                    /* try { // try from 0049acbc to 0049ad9b has its CatchHandler @ 0049b894 */
      local_2b0 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_btn_chara01",0,(Node *)0x0)
      ;
      CSprSSBP_StInfoSSAE_AddAnime(local_2b0,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2b0,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2b0,"03_none",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2b0,"04_wait_dead",0);
      CSprSSBP_StInfoSSAE_AddAnime(local_2b0,"05_tap_dead",0);
      CSprSSBP_StInfoSSAE_BindTouch(local_2b0,-0x120,-0x4c,0x120,0x4c);
      fVar20 = (float)iVar17 * 605.0 + 338.0;
      fVar21 = (float)iVar18 * 166.0 + 186.0;
      CSprSSBP_StInfoSSAE_SetPos(local_2b0,fVar20,fVar21);
      CSprSSBP_StInfoSSAE_SetGroup(local_2b0,*(int *)(((unsigned char *)self) + 0x60));
                    /* try { // try from 0049ada0 to 0049adcb has its CatchHandler @ 0049b86c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      FUN_0049d9c8(acStack_a0,extraout_x1,"%d",local_e4);
      lift_string_lift_string(((lift_string *)frame_2c8),acStack_a0);
                    /* try { // try from 0049adcc to 0049addf has its CatchHandler @ 0049b8a4 */
      lift_string_append(((lift_string *)frame_2c8),"/",1);
                    /* try { // try from 0049ade4 to 0049ae0f has its CatchHandler @ 0049b868 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      FUN_0049d9c8(acStack_a0,extraout_x1_00,"%d",local_e0);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      uVar12 = (ulong)((byte)((unsigned char *)frame_280)[0] >> 1);
      pcVar3 = (char *)(pcVar19);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        uVar12 = (*((ulong *)((char *)frame_280 + 0x8)));
        pcVar3 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 0049ae28 to 0049ae2f has its CatchHandler @ 0049b828 */
      lift_string_append(((lift_string *)frame_2c8),pcVar3,uVar12);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      pvVar2 = (void *)((ulong)((lift_string *)frame_2c8) | 1);
      if (((byte)((unsigned char *)frame_2c8)[0] & 1) != 0) {
        pvVar2 = (*((void **)((char *)frame_2c8 + 0x10)));
      }
                    /* try { // try from 0049ae54 to 0049ae5b has its CatchHandler @ 0049b8a4 */
      CSprSSBP_StInfoSSAE_SetString((int)local_2b0,(char *)0x2,pvVar2);
                    /* try { // try from 0049ae60 to 0049ae6b has its CatchHandler @ 0049b81c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if (local_e4 == 0) {
                    /* try { // try from 0049afd8 to 0049b02b has its CatchHandler @ 0049b8a4 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2b0,4,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2b0,3,false);
        FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2b0) + 0x978),1,0xa7,0x1e,0x1b);
        FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2b0) + 0x978),1,0xe4,0xae,0x7e);
      }
      else {
                    /* try { // try from 0049ae78 to 0049ae93 has its CatchHandler @ 0049b8a4 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_2b0,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_2b0,0,false);
      }
                    /* try { // try from 0049b030 to 0049b03b has its CatchHandler @ 0049b820 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      uVar10 = local_e0;
                    /* try { // try from 0049b044 to 0049b04f has its CatchHandler @ 0049b824 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if ((*((int *)((char *)frame_280 + 0x4))) < (int)uVar10) {
                    /* try { // try from 0049b060 to 0049b06b has its CatchHandler @ 0049b7e8 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
        iVar16 = 1;
        uVar10 = local_e4;
        if (9 < (int)local_e4) {
          do {
            iVar16 = iVar16 + 1;
            bVar1 = 99 < uVar10;
            uVar10 = uVar10 / 10;
          } while (bVar1);
        }
                    /* try { // try from 0049b094 to 0049b09f has its CatchHandler @ 0049b7e4 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
        iVar15 = 1;
        uVar10 = local_e0;
        if (9 < (int)local_e0) {
          do {
            iVar15 = iVar15 + 1;
            bVar1 = 99 < uVar10;
            uVar10 = uVar10 / 10;
          } while (bVar1);
        }
        iVar16 = iVar16 + 2;
        do {
                    /* try { // try from 0049b0d0 to 0049b0ff has its CatchHandler @ 0049b8a8 */
          FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_2b0) + 0x978),iVar16,5,0x65,6);
          FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_2b0) + 0x978),iVar16,0x8b,0xcc,0x8b);
          iVar15 = iVar15 + -1;
          iVar16 = iVar16 + 1;
        } while (iVar15 != 0);
      }
      pSVar6 = (StInfoSSAE *)(local_2b0);
      *(undefined2 *)(((unsigned char *)local_2b0) + 5) = 0x101;
                    /* try { // try from 0049b120 to 0049b147 has its CatchHandler @ 0049b8a4 */
      uVar9 = (decltype(uVar9))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x0,uVar9);
      FLabel_addPositionY(*(FLabel **)(((unsigned char *)local_2b0) + 0x8d8),4.0);
      pSVar6 = (StInfoSSAE *)(local_2b0);
                    /* try { // try from 0049b150 to 0049b17b has its CatchHandler @ 0049b85c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      FUN_0049d9c8(acStack_a0,extraout_x1_01,"%d",(ulong)local_190 & 0xff);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      pcVar3 = (char *)(pcVar19);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        pcVar3 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 0049b18c to 0049b197 has its CatchHandler @ 0049b818 */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x1,pcVar3);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
                    /* try { // try from 0049b1b0 to 0049b1c7 has its CatchHandler @ 0049b8a4 */
      FLabel_addPositionY(*(FLabel **)(((unsigned char *)local_2b0) + 0x928),-1.0);
      FLabel_addPositionY(*(FLabel **)(((unsigned char *)local_2b0) + 0x978),-1.0);
      pSVar6 = (StInfoSSAE *)(local_2b0);
                    /* try { // try from 0049b1d0 to 0049b1fb has its CatchHandler @ 0049b864 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      FUN_0049d9c8(acStack_a0,extraout_x1_02,"%d",local_180);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      pcVar3 = (char *)(pcVar19);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        pcVar3 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 0049b20c to 0049b217 has its CatchHandler @ 0049b810 */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x3,pcVar3);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
      pSVar6 = (StInfoSSAE *)(local_2b0);
                    /* try { // try from 0049b230 to 0049b25b has its CatchHandler @ 0049b860 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      FUN_0049d9c8(acStack_a0,extraout_x1_03,"%d",local_c4);
      lift_string_lift_string(((lift_string *)frame_280),acStack_a0);
      pcVar3 = (char *)(pcVar19);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        pcVar3 = (*((char **)((char *)frame_280 + 0x10)));
      }
                    /* try { // try from 0049b26c to 0049b277 has its CatchHandler @ 0049b80c */
      CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar6,(char *)0x4,pcVar3);
      if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_280 + 0x10))));
      }
                    /* try { // try from 0049b2a8 to 0049b2bf has its CatchHandler @ 0049b8a4 */
      CSprSSBP_StInfoSSAE_SetOffsetUV(local_2b0,"camp_btn_chara",
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar7 * 2 + -2) * 4),
                 *(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(iVar7 * 2 + -1) * 4));
      CSprSSBP_StInfoSSAE_SetPrio(local_2b0,0x2788);
                    /* try { // try from 0049b2c4 to 0049b2cf has its CatchHandler @ 0049b814 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if ((local_ba >> 4 & 1) != 0) {
                    /* try { // try from 0049b2dc to 0049b343 has its CatchHandler @ 0049b87c */
        local_190 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_icon_fx",0,(Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"curse",0);
        CSprSSBP_StInfoSSAE_SetPos(local_190,fVar20,fVar21);
        CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(local_190,0x278a);
        if (iStack_284 == -1) {
                    /* try { // try from 0049b364 to 0049b397 has its CatchHandler @ 0049b87c */
          CSprSSBP_StInfoSSAE_Play(local_190,false);
          iStack_284 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(local_190,false);
        }
        if (local_298 == local_290) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_2a0,&local_190);
        }
        else {
          *local_298 = (undefined8)(local_190);
          local_298 = (undefined8 *)(local_298 + 1);
        }
      }
                    /* try { // try from 0049b39c to 0049b3a7 has its CatchHandler @ 0049b804 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if ((local_ba >> 2 & 1) != 0) {
                    /* try { // try from 0049b3b4 to 0049b453 has its CatchHandler @ 0049b878 */
        local_190 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_icon_fx",0,(Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"paralysis",0);
        CSprSSBP_StInfoSSAE_SetPos(local_190,fVar20,fVar21);
        CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(local_190,0x278a);
        if (iStack_284 == -1) {
          CSprSSBP_StInfoSSAE_Play(local_190,false);
          iStack_284 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(local_190,false);
        }
        if (local_298 == local_290) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_2a0,&local_190);
        }
        else {
          *local_298 = (undefined8)(local_190);
          local_298 = (undefined8 *)(local_298 + 1);
        }
      }
                    /* try { // try from 0049b458 to 0049b463 has its CatchHandler @ 0049b800 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if ((local_ba >> 1 & 1) != 0) {
                    /* try { // try from 0049b470 to 0049b50f has its CatchHandler @ 0049b874 */
        local_190 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_icon_fx",0,(Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"poison",0);
        CSprSSBP_StInfoSSAE_SetPos(local_190,fVar20,fVar21);
        CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(local_190,0x278a);
        if (iStack_284 == -1) {
          CSprSSBP_StInfoSSAE_Play(local_190,false);
          iStack_284 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(local_190,false);
        }
        if (local_298 == local_290) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_2a0,&local_190);
        }
        else {
          *local_298 = (undefined8)(local_190);
          local_298 = (undefined8 *)(local_298 + 1);
        }
      }
                    /* try { // try from 0049b514 to 0049b51f has its CatchHandler @ 0049b808 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0),iVar7);
      if ((local_ba >> 3 & 1) != 0) {
                    /* try { // try from 0049b52c to 0049b5cb has its CatchHandler @ 0049b870 */
        local_190 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),"camp_icon_fx",0,(Node *)0x0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"stone",0);
        CSprSSBP_StInfoSSAE_SetPos(local_190,fVar20,fVar21);
        CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
        CSprSSBP_StInfoSSAE_SetPrio(local_190,0x278a);
        if (iStack_284 == -1) {
          CSprSSBP_StInfoSSAE_Play(local_190,false);
          iStack_284 = 0;
        }
        else {
          CSprSSBP_StInfoSSAE_SetDisp(local_190,false);
        }
        if (local_298 == local_290) {
          lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
                     &local_2a0,&local_190);
        }
        else {
          *local_298 = (undefined8)(local_190);
          local_298 = (undefined8 *)(local_298 + 1);
        }
      }
      pSStack_2a8 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar14 * 8 + 0x78));
                    /* try { // try from 0049b5d8 to 0049b5eb has its CatchHandler @ 0049b8a4 */
      CSprSSBP_StInfoSSAE_SetPrio(pSStack_2a8,0x2789);
      CSprSSBP_StInfoSSAE_SetDisp(pSStack_2a8,true);
      puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x188));
      if (puVar8 == *(undefined8 **)(((unsigned char *)self) + 400)) {
                    /* try { // try from 0049b628 to 0049b633 has its CatchHandler @ 0049b8a4 */
        lift_vector_push_back<CMenuCampMain::CHARA_BUTTON>((void
                    *)(((unsigned char *)self) + 0x180),(CHARA_BUTTON *)&local_2b0);
      }
      else {
        puVar8[1] = (undefined8)(pSStack_2a8);
        *puVar8 = (undefined8)(local_2b0);
                    /* try { // try from 0049b604 to 0049b60b has its CatchHandler @ 0049b7ec */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar8 + 2),(void *)&local_2a0);
        puVar8[5] = (undefined8)(CONCAT44(iStack_284,local_288));
        *(undefined8 **)(((unsigned char *)self) + 0x188) = puVar8 + 6;
      }
      if (((byte)((unsigned char *)frame_2c8)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_2c8 + 0x10))));
      }
      if (local_2a0 != (undefined8 *)0x0) {
        local_298 = (undefined8 *)(local_2a0);
        puVar8 = (undefined8 *)(local_2a0);
LAB_0049ac6c:
        lift_delete(puVar8);
      }
    }
    lVar14 = lVar14 + 1;
    if (iVar17 == 1) {
      iVar18 = iVar18 + 1;
    }
    iVar7 = 0;
    if (iVar17 != 1) {
      iVar7 = iVar17 + 1;
    }
    iVar17 = iVar7;
    if (lVar14 == 4) {
      lVar14 = *(long *)(((unsigned char *)self) + 0x180);
      lVar11 = *(long *)(((unsigned char *)self) + 0x188) - lVar14;
      if (lVar11 != 0) {
        if (*(int *)(lVar14 + 0x28) == -1) {
          CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
          lVar14 = *(long *)(((unsigned char *)self) + 0x180);
          lVar11 = *(long *)(((unsigned char *)self) + 0x188) - lVar14;
        }
        uVar12 = (lVar11 >> 4) * -0x5555555555555555;
        if (1 < uVar12) {
          if (*(int *)(lVar14 + 0x58) == -1) {
            CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),false);
            lVar14 = *(long *)(((unsigned char *)self) + 0x180);
            uVar12 = (*(long *)(((unsigned char *)self) + 0x188) - lVar14 >> 4) * -0x5555555555555555;
          }
          if (2 < uVar12) {
            if (*(int *)(lVar14 + 0x88) == -1) {
              CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),false);
              lVar14 = *(long *)(((unsigned char *)self) + 0x180);
              uVar12 = (*(long *)(((unsigned char *)self) + 0x188) - lVar14 >> 4) * -0x5555555555555555;
            }
            if (3 < uVar12) {
              if (*(int *)(lVar14 + 0xb8) == -1) {
                CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
              }
              puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
              pCVar13 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
              if (pCVar13 == (CVPDataBase *)0x0) {
                pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049b73c to 0049b73f has its CatchHandler @ 0049b7c4 */
                CVPDataBase_CVPDataBase(pCVar13);
                *(CVPDataBase **)puVar5 = pCVar13;
              }
              uVar12 = (decltype(uVar12))CVPDataBase_getIsSkipCampBattleVoice(pCVar13);
              if ((uVar12 & 1) == 0) {
                pCVar13 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
                if (pCVar13 == (CVPDataBase *)0x0) {
                  pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049b764 to 0049b767 has its CatchHandler @ 0049b7c0 */
                  CVPDataBase_CVPDataBase(pCVar13);
                  *(CVPDataBase **)puVar5 = pCVar13;
                }
                CVPDataBase_setIsCampBattleVoiceUpdateFlag(pCVar13,true);
              }
              if (*(long *)(lVar4 + 0x28) != local_90) {
                    /* WARNING: Subroutine does not return */
                __stack_chk_fail();
              }
              return;
            }
          }
        }
      }
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("vector");
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampMain_CreateCharaButton(0x39abe4UL, (void *)static_cast<void (*)(CMenuCampMain *)>(&CMenuCampMain_CreateCharaButton));
