#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0049d9c8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0049d9c8");
// CMenuCampMain @ 0x49a09c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuCampMain_CMenuCampMain() */

void __thiscall CMenuCampMain_CMenuCampMain(CMenuCampMain *self)

{
  void *pvVar1;
  long lVar2;
  char *pcVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  byte bVar7;
  undefined4 uVar8;
  CampDataBaseManager *this_00;
  undefined8 uVar9;
  StInfoSSAE *pSVar10;
  ulong uVar11;
  undefined8 *puVar12;
  undefined8 extraout_x1;
  undefined8 extraout_x1_00;
  long lVar13;
  CVPDataBase *pCVar14;
  CSSBPManager *pCVar15;
  int iVar16;
  float fVar17;
  lift_vreg auVar18;
    alignas(8) unsigned char frame_98[0x18];
    alignas(8) unsigned char frame_80[0x18];
  char acStack_68 [16];
  long local_58;
  
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009dd348, 0, 8);
  uVar9 = (decltype(uVar9))lift_load(&_DAT_009dd340, 0, 8);
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc3cc0, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined **)self = puVar5 + 0x10;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar9;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x188) = 0;
  *(undefined8 *)(((unsigned char *)self) + 400) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1ac) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x19c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1b4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1bc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1bf) = 0;
                    /* try { // try from 0049a124 to 0049a15b has its CatchHandler @ 0049ab7c */
  GControlPad__setEnableVPadCtrl(false);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x18;
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Main");
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar14 == (CVPDataBase *)0x0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049a160 to 0049a163 has its CatchHandler @ 0049aad0 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar5 = pCVar14;
  }
  ((unsigned char *)pCVar14)[0xa1e] = (unsigned char)0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
                    /* try { // try from 0049a174 to 0049a17b has its CatchHandler @ 0049ab7c */
  this_00 = (CampDataBaseManager *)(lift_new(1));
                    /* try { // try from 0049a180 to 0049a183 has its CatchHandler @ 0049ab50 */
  CampDataBaseManager_CampDataBaseManager(this_00);
  *(CampDataBaseManager **)(((unsigned char *)self) + 0xe0) = this_00;
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar15 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar15 == (CSSBPManager *)0x0) {
                    /* try { // try from 0049a198 to 0049a19f has its CatchHandler @ 0049ab7c */
    pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049a1a4 to 0049a1a7 has its CatchHandler @ 0049aacc */
    CSSBPManager_CSSBPManager(pCVar15);
    *(CSSBPManager **)puVar6 = pCVar15;
  }
                    /* try { // try from 0049a1ac to 0049a1c7 has its CatchHandler @ 0049ab7c */
  uVar8 = (decltype(uVar8))CSSBPManager_CreateGroup(pCVar15);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar8;
  pCVar15 = (CSSBPManager *)(*(CSSBPManager **)puVar6);
  if (pCVar15 == (CSSBPManager *)0x0) {
    pCVar15 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049a1cc to 0049a1cf has its CatchHandler @ 0049aac8 */
    CSSBPManager_CSSBPManager(pCVar15);
    *(CSSBPManager **)puVar6 = pCVar15;
  }
                    /* try { // try from 0049a1d4 to 0049a1f3 has its CatchHandler @ 0049ab7c */
  uVar9 = (decltype(uVar9))CSSBPManager_LoadSSBP(pCVar15,0);
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = uVar9;
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
  if (pCVar14 == (CVPDataBase *)0x0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049a1f8 to 0049a1fb has its CatchHandler @ 0049aac4 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar5 = pCVar14;
  }
                    /* try { // try from 0049a200 to 0049a253 has its CatchHandler @ 0049ab7c */
  CVPDataBase_setGoTitleInCampFlag(pCVar14,false);
  bVar7 = CampDataBaseManager_isWorldMap();
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  ((unsigned char *)self)[0x198] = (unsigned char)(bVar7 & 1);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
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
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampMainPosTbl_00bc2f90, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x68),0xf,(void *)0x0,(StAutoBindOption *)0x0);
  lVar13 = 0x68;
  pSVar10 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  while( true ) {
    if (pSVar10 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0049a278 to 0049a287 has its CatchHandler @ 0049ab80 */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar10,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + lVar13),0x2711);
    }
    lVar13 = lVar13 + 8;
    if (lVar13 == 0xe0) break;
    pSVar10 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar13));
  }
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
  if (pCVar14 == (CVPDataBase *)0x0) {
                    /* try { // try from 0049a294 to 0049a29b has its CatchHandler @ 0049ab7c */
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049a2a0 to 0049a2a3 has its CatchHandler @ 0049aac0 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar5 = pCVar14;
  }
                    /* try { // try from 0049a2a8 to 0049a2c3 has its CatchHandler @ 0049ab7c */
  CVPDataBase_setShowCampDotChara(pCVar14,false);
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
  if (pCVar14 == (CVPDataBase *)0x0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049a2c8 to 0049a2cb has its CatchHandler @ 0049aabc */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar5 = pCVar14;
  }
                    /* try { // try from 0049a2d0 to 0049a4af has its CatchHandler @ 0049ab7c */
  CVPDataBase_createCommonBackScreen((uint)pCVar14);
  pSVar10 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x140) = pSVar10;
  fVar17 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar10,fVar17,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x140) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x148) = *(StInfoSSAE **)(((unsigned char *)self) + 0xa8);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x148) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),0x2788);
  CMenuCampMain_CreateCharaButton(self);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x150) = *(StInfoSSAE **)(((unsigned char *)self) + 0xb0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x150) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x158) = *(StInfoSSAE **)(((unsigned char *)self) + 0xb8);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x158) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x160) = *(StInfoSSAE **)(((unsigned char *)self) + 0xc0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  uVar11 = (decltype(uVar11))CampDataBaseManager_isEnterGodMode();
  if ((uVar11 & 1) == 0) {
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),2,false);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x160) + 5) = 0;
  }
  else {
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x160) + 5) = 0x101;
  }
  *(StInfoSSAE **)(((unsigned char *)self) + 0x168) = *(StInfoSSAE **)(((unsigned char *)self) + 200);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  uVar11 = (decltype(uVar11))CampDataBaseManager_isEnterRestMode();
  if ((uVar11 & 1) == 0) {
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),2,false);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x168) + 5) = 0;
  }
  else {
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x168) + 5) = 0x101;
  }
  *(StInfoSSAE **)(((unsigned char *)self) + 0x170) = *(StInfoSSAE **)(((unsigned char *)self) + 0xd0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x170) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x170),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x178) = *(StInfoSSAE **)(((unsigned char *)self) + 0xd8);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x178) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x178),0x2788);
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x98);
  *(undefined8 *)(((unsigned char *)self) + 0x128) = *(undefined8 *)(((unsigned char *)self) + 0x70);
  *(undefined8 *)(((unsigned char *)self) + 0x130) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 0049a4c4 to 0049a4eb has its CatchHandler @ 0049ab74 */
  auVar18 = CampDataBaseManager_getCommonData(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
  FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%d",*(undefined1 *)(LIFT_LANE(auVar18, 0, 8) + 0xf));
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a500 to 0049a50b has its CatchHandler @ 0049ab3c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x0,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a524 to 0049a54b has its CatchHandler @ 0049ab70 */
  auVar18 = CampDataBaseManager_getNowPriod(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
  FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%d",LIFT_LANE(auVar18, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a560 to 0049a56b has its CatchHandler @ 0049ab38 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x1,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a584 to 0049a5ab has its CatchHandler @ 0049ab6c */
  auVar18 = CampDataBaseManager_getPriodMax(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
  FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%d",LIFT_LANE(auVar18, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a5c0 to 0049a5cb has its CatchHandler @ 0049ab34 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x2,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
                    /* try { // try from 0049a5dc to 0049a5df has its CatchHandler @ 0049ab30 */
  auVar18 = Lib_SceneManasger_GetGameTime();
  iVar16 = LIFT_LANE(auVar18, 0, 4) + (int)(LIFT_LANE(auVar18, 0, 8) / 0xe10) * -0xe10;
  if (iVar16 < 600) {
                    /* try { // try from 0049a628 to 0049a637 has its CatchHandler @ 0049ab04 */
    lift_string_lift_string(((lift_string *)frame_80),"0");
                    /* try { // try from 0049a638 to 0049a65b has its CatchHandler @ 0049ab1c */
    FUN_0049d9c8(acStack_68,extraout_x1,"%d",iVar16 / 0x3c);
    lift_string_lift_string(((lift_string *)frame_98),acStack_68);
    uVar11 = (ulong)((byte)((unsigned char *)frame_98)[0] >> 1);
    pcVar3 = (char *)((ulong)((lift_string *)frame_98) | 1);
    if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
      uVar11 = (*((ulong *)((char *)frame_98 + 0x8)));
      pcVar3 = (*((char **)((char *)frame_98 + 0x10)));
    }
                    /* try { // try from 0049a678 to 0049a67f has its CatchHandler @ 0049aae8 */
    lift_string_append(((lift_string *)frame_80),pcVar3,uVar11);
    if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
      lift_delete((*((char **)((char *)frame_98 + 0x10))));
    }
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049a6ac to 0049a6b3 has its CatchHandler @ 0049aae4 */
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x130),(char *)0x4,pvVar1);
  }
  else {
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a6bc to 0049a6df has its CatchHandler @ 0049ab2c */
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%d",iVar16 / 0x3c);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049a6f4 to 0049a6ff has its CatchHandler @ 0049ab00 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x4,pvVar1);
  }
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  if (iVar16 % 0x3c < 10) {
                    /* try { // try from 0049a720 to 0049a72f has its CatchHandler @ 0049aae0 */
    lift_string_lift_string(((lift_string *)frame_80),"0");
                    /* try { // try from 0049a730 to 0049a753 has its CatchHandler @ 0049ab14 */
    FUN_0049d9c8(acStack_68,extraout_x1_00,"%d",iVar16 % 0x3c);
    lift_string_lift_string(((lift_string *)frame_98),acStack_68);
    uVar11 = (ulong)((byte)((unsigned char *)frame_98)[0] >> 1);
    pcVar3 = (char *)((ulong)((lift_string *)frame_98) | 1);
    if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
      uVar11 = (*((ulong *)((char *)frame_98 + 0x8)));
      pcVar3 = (*((char **)((char *)frame_98 + 0x10)));
    }
                    /* try { // try from 0049a770 to 0049a777 has its CatchHandler @ 0049aad8 */
    lift_string_append(((lift_string *)frame_80),pcVar3,uVar11);
    if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
      lift_delete((*((char **)((char *)frame_98 + 0x10))));
    }
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049a7a4 to 0049a7ab has its CatchHandler @ 0049aad4 */
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x130),(char *)0x3,pvVar1);
  }
  else {
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a7b4 to 0049a7d7 has its CatchHandler @ 0049ab18 */
    FUN_0049d9c8(acStack_68);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049a7ec to 0049a7f7 has its CatchHandler @ 0049aadc */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x3,pvVar1);
  }
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a80c to 0049a82f has its CatchHandler @ 0049ab60 */
  FUN_0049d9c8(acStack_68);
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a844 to 0049a84f has its CatchHandler @ 0049ab10 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x5,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a868 to 0049a88f has its CatchHandler @ 0049ab68 */
  auVar18 = CampDataBaseManager_getMatPower(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
  FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%u",LIFT_LANE(auVar18, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a8a4 to 0049a8af has its CatchHandler @ 0049ab0c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x6,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 0049a8c8 to 0049a8ef has its CatchHandler @ 0049ab64 */
  auVar18 = CampDataBaseManager_getValkyrieValuePoint();
  FUN_0049d9c8(acStack_68,LIFT_LANE(auVar18, 8, 8),"%d",LIFT_LANE(auVar18, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)frame_80),acStack_68);
  pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
  }
                    /* try { // try from 0049a904 to 0049a90f has its CatchHandler @ 0049ab08 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x7,pvVar1);
  if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
                    /* try { // try from 0049a924 to 0049aa27 has its CatchHandler @ 0049ab78 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),0x271a);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0x8d8),14.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0x928),12.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0x978),12.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0x9c8),12.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0xa18),12.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0xa68),12.0);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0xab8),12.0,-2.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x130) + 0xb08),12.0);
  puVar12 = (undefined8 *)(operator_new__(0x50));
  *(undefined8 **)(((unsigned char *)self) + 0xf0) = puVar12;
  *puVar12 = (undefined8)(0);
  *(undefined1 *)(puVar12 + 1) = 0;
  puVar12[2] = (undefined8)(0);
  *(undefined1 *)(puVar12 + 3) = 0;
  puVar12[4] = (undefined8)(0);
  *(undefined1 *)(puVar12 + 5) = 0;
  puVar12[6] = (undefined8)(0);
  *(undefined1 *)(puVar12 + 7) = 0;
  puVar12[8] = (undefined8)(0);
  *(undefined1 *)(puVar12 + 9) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x11c) = 0x100000000;
  *(undefined8 *)(((unsigned char *)self) + 0x114) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xf8) = 1;
  *(undefined8 *)(((unsigned char *)self) + 0x104) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xfc) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x1b8) = 0x101;
  *(undefined2 *)(((unsigned char *)self) + 0x1c1) = 0;
  pCVar14 = (CVPDataBase *)(*(CVPDataBase **)puVar5);
  if (pCVar14 == (CVPDataBase *)0x0) {
    pCVar14 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049aa2c to 0049aa2f has its CatchHandler @ 0049aab8 */
    CVPDataBase_CVPDataBase(pCVar14);
    *(CVPDataBase **)puVar5 = pCVar14;
  }
  if ((*(byte *)PTR_ItemInitData_00bc3af0
             [(ulong)*(ushort *)(*(long *)(((unsigned char *)pCVar14) + 0x30) + 0x14) * 0x20 + -7] >> 5 & 1) == 0) {
                    /* try { // try from 0049aa50 to 0049aa87 has its CatchHandler @ 0049ab78 */
    CVPDataBase_setCampValEquArrow(pCVar14,false);
  }
  else {
    CVPDataBase_setCampValEquArrow(pCVar14,true);
  }
  uVar11 = (decltype(uVar11))CampDataBaseManager_isBackBattlePrac();
  if ((uVar11 & 1) != 0) {
    CMenuCampMain_changeScene(self,9,0);
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampMain_CMenuCampMain(0x39a09cUL, (void *)static_cast<void (*)(CMenuCampMain *)>(&CMenuCampMain_CMenuCampMain));
