#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_004ca4f4(...);
// createCharaInfo @ 0x4c905c

/* CommonDialog_createCharaInfo(CampDataBaseManager*, int, int) */

void __thiscall
CommonDialog_createCharaInfo(CommonDialog *self,CampDataBaseManager *param_1,int param_2,int param_3)

{
  bool bVar1;
  void *pvVar2;
  ulong uVar3;
  char *pcVar4;
  long lVar5;
  bool bVar6;
  undefined *puVar7;
  uint uVar8;
  CSprSSBP *pCVar9;
  undefined8 uVar10;
  StInfoSSAE *pSVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  int iVar14;
  CSSBPManager *pCVar15;
  long lVar16;
  int iVar17;
  uint local_2ac;
    alignas(8) unsigned char frame_2a8[0x18];
  StInfoSSAE *local_290;
  undefined4 uStack_288;
  undefined4 uStack_284;
    alignas(8) unsigned char frame_280[0x18];
    alignas(8) unsigned char frame_190[0x18];
  undefined8 uStack_178;
  byte local_f4;
  uint local_e4;
  uint local_e0;
  char acStack_98 [16];
  long local_88;
  
  lVar5 = tpidr_el0;
  local_88 = *(long *)(lVar5 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar10 = (decltype(uVar10))lift_load(&DAT_009e86d0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar10;
  if (649.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar7 = (decltype(puVar7))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_290 = (StInfoSSAE *)0x0;
  uStack_288 = 0xffffffff;
  if (param_2 == 1) {
    pCVar15 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (pCVar15 == (CSSBPManager *)0x0) {
      pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c919c to 004c919f has its CatchHandler @ 004c9f6c */
      CSSBPManager_CSSBPManager(pCVar15);
      *(CSSBPManager **)puVar7 = pCVar15;
    }
    pCVar9 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar15,5);
    local_290 = (StInfoSSAE *)
                CSprSSBP_CreateSSAE(pCVar9,"dlg_param01",*(int *)(((unsigned char *)self) + 0x2e4) + 9,
                           *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (local_290 == (StInfoSSAE *)0x0) goto LAB_004c9ec8;
    CSprSSBP_StInfoSSAE_AddAnime(local_290,"01_pty",0);
    local_2ac = 0xffffffff;
    bVar6 = true;
  }
  else {
    if ((param_2 == 2) || (param_2 == 0x19)) {
      pCVar15 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar15 == (CSSBPManager *)0x0) {
        pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c9130 to 004c9133 has its CatchHandler @ 004c9f74 */
        CSSBPManager_CSSBPManager(pCVar15);
        *(CSSBPManager **)puVar7 = pCVar15;
      }
      pCVar9 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar15,5);
      local_290 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(pCVar9,"dlg_param04",*(int *)(((unsigned char *)self) + 0x2e4) + 9,
                             *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (local_290 == (StInfoSSAE *)0x0) goto LAB_004c9ec8;
      CSprSSBP_StInfoSSAE_AddAnime(local_290,"01_pty",0);
      local_2ac = 2;
    }
    else {
      CampDataBaseManager_getCharaInfo(param_1,param_2);
      pCVar15 = (CSSBPManager *)(*(CSSBPManager **)puVar7);
      if ((local_f4 >> 1 & 1) == 0) {
        if (pCVar15 == (CSSBPManager *)0x0) {
          pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c9220 to 004c9223 has its CatchHandler @ 004c9f68 */
          CSSBPManager_CSSBPManager(pCVar15);
          *(CSSBPManager **)puVar7 = pCVar15;
        }
        pCVar9 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar15,5);
        local_290 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(pCVar9,"dlg_param02",*(int *)(((unsigned char *)self) + 0x2e4) + 9,
                               *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
        if (local_290 == (StInfoSSAE *)0x0) goto LAB_004c9ec8;
        CSprSSBP_StInfoSSAE_AddAnime(local_290,"01_pty",0);
        bVar6 = false;
        local_2ac = 0;
        goto LAB_004c9270;
      }
      if (pCVar15 == (CSSBPManager *)0x0) {
        pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c9f0c to 004c9f0f has its CatchHandler @ 004c9f64 */
        CSSBPManager_CSSBPManager(pCVar15);
        *(CSSBPManager **)puVar7 = pCVar15;
      }
      pCVar9 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar15,5);
      local_290 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(pCVar9,"dlg_param03",*(int *)(((unsigned char *)self) + 0x2e4) + 9,
                             *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
      if (local_290 == (StInfoSSAE *)0x0) goto LAB_004c9ec8;
      CSprSSBP_StInfoSSAE_AddAnime(local_290,"01_pty",0);
      local_2ac = 1;
    }
    bVar6 = false;
  }
LAB_004c9270:
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0x8d8),172.0,84.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0x928),267.0,137.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0x978),317.0,188.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0x9c8),317.0,225.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xa18),317.0,281.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xa68),317.0,307.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xab8),317.0,333.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xb08),317.0,359.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xb58),317.0,395.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xba8),317.0,421.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xbf8),317.0,445.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xc48),317.0,473.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xc98),317.0,499.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xce8),317.0,525.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xd38),317.0,562.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xd88),317.0,586.0);
  FLabel_setPosition(*(FLabel **)(((unsigned char *)local_290) + 0xdd8),317.0,632.0);
  FLabel_addPositionX(*(FLabel **)(((unsigned char *)local_290) + 0x8d8),-14.0);
  pSVar11 = (StInfoSSAE *)(local_290);
  uVar10 = (decltype(uVar10))CampDataBaseManager_getCharaName(param_1,param_2);
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x0,uVar10);
  pSVar11 = (StInfoSSAE *)(local_290);
  uVar10 = (decltype(uVar10))CampDataBaseManager_getCharaClassName(param_1,param_2);
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x1,uVar10);
  pSVar11 = (StInfoSSAE *)(local_290);
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c94e4 to 004c94ef has its CatchHandler @ 004ca028 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x2,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_2a8),acStack_98);
                    /* try { // try from 004c9528 to 004c953b has its CatchHandler @ 004ca098 */
  lift_string_append(((lift_string *)frame_2a8),"/",1);
                    /* try { // try from 004c953c to 004c9567 has its CatchHandler @ 004ca074 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  uVar3 = (ulong)((byte)((unsigned char *)frame_280)[0] >> 1);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    uVar3 = (*((ulong *)((char *)frame_280 + 0x8)));
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9584 to 004c958b has its CatchHandler @ 004ca018 */
  lift_string_append(((lift_string *)frame_2a8),pcVar4,uVar3);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pvVar2 = (void *)((ulong)((lift_string *)frame_2a8) | 1);
  if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
    pvVar2 = (*((void **)((char *)frame_2a8 + 0x10)));
  }
                    /* try { // try from 004c95b4 to 004c95bb has its CatchHandler @ 004ca098 */
  CSprSSBP_StInfoSSAE_SetString((int)local_290,(char *)0x3,pvVar2);
                    /* try { // try from 004c95bc to 004c95cb has its CatchHandler @ 004ca014 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  if (local_e4 == 0) {
                    /* try { // try from 004c95dc to 004c960b has its CatchHandler @ 004ca098 */
    FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x9c8),1,0xa7,0x1e,0x1b);
    FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x9c8),1,0xe4,0xae,0x7e);
  }
                    /* try { // try from 004c960c to 004c961b has its CatchHandler @ 004ca010 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  uVar8 = local_e0;
                    /* try { // try from 004c9620 to 004c962f has its CatchHandler @ 004ca00c */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  if ((*((int *)((char *)frame_280 + 0x4))) < (int)uVar8) {
                    /* try { // try from 004c963c to 004c964b has its CatchHandler @ 004c9fc8 */
    CampDataBaseManager_getCharaInfo(param_1,param_2);
    iVar14 = 1;
    if (9 < (int)local_e4) {
      do {
        iVar14 = iVar14 + 1;
        bVar1 = 99 < local_e4;
        local_e4 = local_e4 / 10;
      } while (bVar1);
    }
                    /* try { // try from 004c9678 to 004c9687 has its CatchHandler @ 004c9fc4 */
    CampDataBaseManager_getCharaInfo(param_1,param_2);
    iVar17 = 1;
    if (9 < (int)local_e0) {
      do {
        iVar17 = iVar17 + 1;
        bVar1 = 99 < local_e0;
        local_e0 = local_e0 / 10;
      } while (bVar1);
    }
    iVar14 = iVar14 + 2;
    do {
                    /* try { // try from 004c96c0 to 004c96ef has its CatchHandler @ 004ca09c */
      FLabel_setColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x9c8),iVar14,5,0x65,6);
      FLabel_setShadowColorOneShot(*(FLabel **)(((unsigned char *)local_290) + 0x9c8),iVar14,0x8b,0xcc,0x8b);
      iVar17 = iVar17 + -1;
      iVar14 = iVar14 + 1;
    } while (iVar17 != 0);
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9700 to 004c972b has its CatchHandler @ 004ca070 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9740 to 004c974b has its CatchHandler @ 004ca008 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x4,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9760 to 004c978b has its CatchHandler @ 004ca06c */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c97a0 to 004c97ab has its CatchHandler @ 004ca004 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x5,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c97c0 to 004c97eb has its CatchHandler @ 004ca068 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9800 to 004c980b has its CatchHandler @ 004ca000 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x6,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9820 to 004c984b has its CatchHandler @ 004ca064 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9860 to 004c986b has its CatchHandler @ 004c9ffc */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x7,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9880 to 004c98ab has its CatchHandler @ 004ca060 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c98c0 to 004c98cb has its CatchHandler @ 004c9ff8 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x8,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c98e0 to 004c990b has its CatchHandler @ 004ca05c */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9920 to 004c992b has its CatchHandler @ 004c9ff4 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0x9,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9940 to 004c996b has its CatchHandler @ 004ca058 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9980 to 004c998b has its CatchHandler @ 004c9ff0 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xa,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c99a0 to 004c99cb has its CatchHandler @ 004ca054 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c99e0 to 004c99eb has its CatchHandler @ 004c9fec */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xb,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9a00 to 004c9a2b has its CatchHandler @ 004ca050 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9a40 to 004c9a4b has its CatchHandler @ 004c9fe8 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xc,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9a60 to 004c9a8b has its CatchHandler @ 004ca04c */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9aa0 to 004c9aab has its CatchHandler @ 004c9fe4 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xd,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9ac0 to 004c9aeb has its CatchHandler @ 004ca048 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9b00 to 004c9b0b has its CatchHandler @ 004c9fe0 */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xe,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  pSVar11 = (StInfoSSAE *)(local_290);
                    /* try { // try from 004c9b20 to 004c9b4b has its CatchHandler @ 004ca044 */
  CampDataBaseManager_getCharaInfo(param_1,param_2);
  FUN_004ca4f4(acStack_98);
  lift_string_lift_string(((lift_string *)frame_280),acStack_98);
  pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
  }
                    /* try { // try from 004c9b60 to 004c9b6b has its CatchHandler @ 004c9fdc */
  CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar11,(char *)0xf,pcVar4);
  if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
    lift_delete((*((char **)((char *)frame_280 + 0x10))));
  }
  iVar14 = (int)local_290;
  if (bVar6) {
                    /* try { // try from 004c9b84 to 004c9ba7 has its CatchHandler @ 004ca03c */
    CampDataBaseManager_getValMemoryLimit();
    FUN_004ca4f4(acStack_98);
    lift_string_lift_string
              ((lift_string *)
               ((ulong *)((char *)frame_190 + 0x0)),acStack_98);
    pcVar4 = (char *)((ulong)((ulong *)((char *)frame_190 + 0x0)) | 1);
    if (((*((ulong *)((char *)frame_190 + 0x0))) & 1) != 0) {
      pcVar4 = (*((char **)((char *)frame_190 + 0x10)));
    }
                    /* try { // try from 004c9bbc to 004c9bc7 has its CatchHandler @ 004c9fb0 */
    CSprSSBP_StInfoSSAE_SetString(iVar14,(char *)0x10,pcVar4);
LAB_004c9c24:
    if (((*((ulong *)((char *)frame_190 + 0x0))) & 1) != 0) {
      lift_delete((*((char **)((char *)frame_190 + 0x10))));
    }
  }
  else {
    if (local_2ac < 2) {
                    /* try { // try from 004c9bdc to 004c9c03 has its CatchHandler @ 004c9fd8 */
      CampDataBaseManager_GetHeroAptitude(param_1,param_2);
      FUN_004ca4f4(acStack_98);
      lift_string_lift_string
                ((lift_string *)
                 ((ulong *)((char *)frame_190 + 0x0)),acStack_98);
      pcVar4 = (char *)((ulong)((ulong *)((char *)frame_190 + 0x0)) | 1);
      if (((*((ulong *)((char *)frame_190 + 0x0))) & 1) != 0) {
        pcVar4 = (*((char **)((char *)frame_190 + 0x10)));
      }
                    /* try { // try from 004c9c18 to 004c9c23 has its CatchHandler @ 004c9f70 */
      CSprSSBP_StInfoSSAE_SetString(iVar14,(char *)0x10,pcVar4);
      goto LAB_004c9c24;
    }
                    /* try { // try from 004c9c38 to 004c9c4b has its CatchHandler @ 004ca098 */
    CSprSSBP_StInfoSSAE_SetString(iVar14,(char *)0x10,&DAT_00a3a3e5);
  }
  lVar16 = 0x8d8;
  do {
                    /* try { // try from 004c9c64 to 004c9c7b has its CatchHandler @ 004ca0ac */
    FLabel_setNode(*(FLabel **)(((unsigned char *)local_290) + lVar16),*(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    FLabel_setOrder(*(FLabel **)(((unsigned char *)local_290) + lVar16),*(int *)(((unsigned char *)self) + 0x2e4) + 0xb);
    lVar16 = lVar16 + 0x50;
  } while (lVar16 != 0xe28);
                    /* try { // try from 004c9c8c to 004c9cef has its CatchHandler @ 004ca098 */
  CSprSSBP_StInfoSSAE_SetPos(local_290,640.0,360.0);
  puVar12 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
  if (puVar12 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
    lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_290);
  }
  else {
    puVar12[1] = (undefined8)(CONCAT44(uStack_284,uStack_288));
    *puVar12 = (undefined8)(local_290);
    *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar12 + 2;
  }
  CommonDialog_addCustomCnaselButton(self,param_3,1150.0,70.0);
  *(int *)(((unsigned char *)self) + 0x254) = param_3;
  pCVar15 = (CSSBPManager *)(*(CSSBPManager **)puVar7);
  if (pCVar15 == (CSSBPManager *)0x0) {
                    /* try { // try from 004c9cfc to 004c9d03 has its CatchHandler @ 004ca040 */
    pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c9d08 to 004c9d0b has its CatchHandler @ 004c9fa4 */
    CSSBPManager_CSSBPManager(pCVar15);
    *(CSSBPManager **)puVar7 = pCVar15;
  }
                    /* try { // try from 004c9d10 to 004c9d37 has its CatchHandler @ 004ca040 */
  pCVar9 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar15,5);
  pSVar11 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(pCVar9,"camp_sts_chara",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  if (pSVar11 != (StInfoSSAE *)0x0) {
                    /* try { // try from 004c9d40 to 004c9d4f has its CatchHandler @ 004c9fd4 */
    lift_string_lift_string(((lift_string *)frame_280),"");
    if (param_2 < 0xb) {
                    /* try { // try from 004c9d58 to 004c9d6b has its CatchHandler @ 004ca078 */
      lift_string_append(((lift_string *)frame_280),"0",1);
                    /* try { // try from 004c9d6c to 004c9d87 has its CatchHandler @ 004c9fd0 */
      FUN_004ca4f4(acStack_98);
      lift_string_lift_string
                ((lift_string *)
                 ((ulong *)((char *)frame_190 + 0x0)),acStack_98);
      uVar3 = (*((ulong *)((char *)frame_190 + 0x0))) >> 1 & 0x7f;
      pcVar4 = (char *)((ulong)((ulong *)((char *)frame_190 + 0x0)) | 1);
      if (((*((ulong *)((char *)frame_190 + 0x0))) & 1) != 0) {
        uVar3 = (*((ulong *)((char *)frame_190 + 0x8)));
        pcVar4 = (*((char **)((char *)frame_190 + 0x10)));
      }
                    /* try { // try from 004c9da4 to 004c9dab has its CatchHandler @ 004c9f84 */
      lift_string_append(((lift_string *)frame_280),pcVar4,uVar3);
    }
    else {
                    /* try { // try from 004c9db0 to 004c9dcb has its CatchHandler @ 004c9fcc */
      FUN_004ca4f4(acStack_98);
      lift_string_lift_string
                ((lift_string *)
                 ((ulong *)((char *)frame_190 + 0x0)),acStack_98);
      uVar3 = (*((ulong *)((char *)frame_190 + 0x0))) >> 1 & 0x7f;
      pcVar4 = (char *)((ulong)((ulong *)((char *)frame_190 + 0x0)) | 1);
      if (((*((ulong *)((char *)frame_190 + 0x0))) & 1) != 0) {
        uVar3 = (*((ulong *)((char *)frame_190 + 0x8)));
        pcVar4 = (*((char **)((char *)frame_190 + 0x10)));
      }
                    /* try { // try from 004c9de8 to 004c9def has its CatchHandler @ 004c9f80 */
      lift_string_append(((lift_string *)frame_280),pcVar4,uVar3);
    }
    if (((byte)(*((ulong *)((char *)frame_190 + 0x0)))._0_1_ & 1) != 0) {
      lift_delete((*((char **)((char *)frame_190 + 0x10))));
    }
    pcVar4 = (char *)((ulong)((lift_string *)frame_280) | 1);
    if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
      pcVar4 = (*((char **)((char *)frame_280 + 0x10)));
    }
                    /* try { // try from 004c9e18 to 004c9e8b has its CatchHandler @ 004ca078 */
    CSprSSBP_StInfoSSAE_AddAnime(pSVar11,pcVar4,0);
    CSprSSBP_StInfoSSAE_ChangeAnime(pSVar11,0,false);
    CSprSSBP_StInfoSSAE_Play(pSVar11,false);
    CSprSSBP_StInfoSSAE_SetPos(pSVar11,640.0,360.0);
    (*((ulong *)((char *)frame_190 + 0x8))) = 0;
    (*((ulong *)((char *)frame_190 + 0x0))) = 0;
    uStack_178 = 0;
    (*((char **)((char *)frame_190 + 0x10))) = (char *)0x0;
    puVar12 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    if ((void *)puVar12 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
      puVar13 = (undefined8 *)(puVar12 + 4);
      puVar12[1] = (undefined8)(0);
      *puVar12 = (undefined8)(0);
      puVar12[3] = (undefined8)(0);
      puVar12[2] = (undefined8)(0);
      *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar13;
    }
    else {
      lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                  *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)((ulong *)((char *)frame_190 + 0x0)));
      puVar13 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
    }
    puVar13[-4] = (undefined8)(pSVar11);
    *(undefined4 *)(puVar13 + -2) = 0;
    *(undefined2 *)((long)puVar13 + -0xc) = 0x101;
    puVar13[-3] = (undefined8)(0xffffffff);
    if (((byte)((unsigned char *)frame_280)[0] & 1) != 0) {
      lift_delete((*((char **)((char *)frame_280 + 0x10))));
    }
  }
  if (((byte)((unsigned char *)frame_2a8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_2a8 + 0x10))));
  }
LAB_004c9ec8:
  if (*(long *)(lVar5 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createCharaInfo(0x3c905cUL, (void *)static_cast<void (*)(CommonDialog *, CampDataBaseManager *, int, int)>(&CommonDialog_createCharaInfo));
