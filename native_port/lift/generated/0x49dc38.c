#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long FUN_0049f4ac(...);
// CMenuCampCharaStateSkillGet @ 0x49dc38

/* CMenuCampCharaStateSkillGet_CMenuCampCharaStateSkillGet(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateSkillGet_CMenuCampCharaStateSkillGet(CMenuCampCharaStateSkillGet *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  ulong uVar1;
  int iVar2;
  byte bVar3;
  long lVar4;
  undefined *puVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  ScrollModule *this_00;
  undefined8 uVar9;
  Node *pNVar10;
  void *pvVar11;
  undefined8 *puVar12;
  void *pvVar13;
  long lVar14;
  ulong uVar15;
  CSSBPManager *this_01;
  StInfoSSAE *pSVar16;
  undefined8 uVar17;
  CSprSSBP *this_02;
  CampDataBaseManager *this_03;
  size_t __n;
  void *pvVar18;
  int iVar19;
  ulong uVar20;
  undefined1 uVar21;
  ulong uVar22;
  float fVar23;
  int local_194;
    alignas(8) unsigned char frame_190[0x18];
  undefined4 uStack_178;
  undefined3 uStack_174;
  byte abStack_10a [138];
  char acStack_80 [16];
  long local_70;
  
  lVar4 = tpidr_el0;
  local_70 = *(long *)(lVar4 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc5000, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined **)self = puVar5 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xd8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe8) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa8) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x30;
                    /* try { // try from 0049dcb0 to 0049dcc7 has its CatchHandler @ 0049e67c */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Skill_Get");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 0049dccc to 0049dcff has its CatchHandler @ 0049e640 */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x2788,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 200) = this_00;
                    /* try { // try from 0049dd04 to 0049dd2b has its CatchHandler @ 0049e67c */
  ScrollModule_addScrollBar(this_00,0x2788,4.0);
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049dd30 to 0049dd33 has its CatchHandler @ 0049e638 */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar5 = this_01;
  }
                    /* try { // try from 0049dd38 to 0049dd77 has its CatchHandler @ 0049e67c */
  uVar6 = (decltype(uVar6))CSSBPManager_CreateGroup(this_01);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateSkillGetPosTbl_00bc0948, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),5,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0049dd84 to 0049de03 has its CatchHandler @ 0049e654 */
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
  pSVar16 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xa0) = pSVar16;
                    /* try { // try from 0049de0c to 0049df2b has its CatchHandler @ 0049e67c */
  fVar23 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar16,fVar23,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2788);
  *(undefined4 *)(((unsigned char *)self) + 0xec) = *(undefined4 *)(((unsigned char *)param_1) + 0x1b0);
  iVar19 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  *(int *)(((unsigned char *)self) + 0xf0) = iVar19;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),iVar19 + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2779);
  switch(*(undefined4 *)(((unsigned char *)self) + 0xec)) {
  case 0:
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),5,false);
    break;
  case 1:
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),6,false);
    break;
  case 2:
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),7,false);
    break;
  case 3:
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),4,false);
  }
  uVar17 = *(undefined8 *)(((unsigned char *)self) + 0x88);
  uVar9 = (decltype(uVar9))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
  CSprSSBP_StInfoSSAE_SetString((int)uVar17,(char *)0x0,uVar9);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x8d8),-14.0,3.0);
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x88);
                    /* try { // try from 0049df38 to 0049df5b has its CatchHandler @ 0049e650 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
  FUN_0049f4ac(acStack_80);
  lift_string_lift_string(((lift_string *)frame_190),acStack_80);
  pvVar13 = (void *)((ulong)((lift_string *)frame_190) | 1);
  if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
    pvVar13 = (*((void **)((char *)frame_190 + 0x10)));
  }
                    /* try { // try from 0049df70 to 0049df7b has its CatchHandler @ 0049e63c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x1,pvVar13);
  if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_190 + 0x10))));
  }
                    /* try { // try from 0049df90 to 0049dfaf has its CatchHandler @ 0049e67c */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x88),(char *)0x2,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes1_00bc3390, 0, 8));
                    /* try { // try from 0049dfbc to 0049dfc3 has its CatchHandler @ 0049e64c */
  CampDataBaseManager_getStudyAndStudyAbleSkillNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0),*(int *)(((unsigned char *)self) + 0xec),
             (void *)(((unsigned char *)self) + 0xf8));
  lVar14 = *(long *)(((unsigned char *)self) + 0xf8);
  if (*(long *)(((unsigned char *)self) + 0x100) != lVar14) {
    iVar19 = 0;
    pvVar13 = (void *)((ulong)((lift_string *)frame_190) | 1);
    local_194 = 0;
    uVar1 = 1;
    uVar22 = 0;
    do {
      uVar20 = uVar1;
      uVar6 = *(undefined4 *)(lVar14 + uVar22 * 4);
                    /* try { // try from 0049e054 to 0049e083 has its CatchHandler @ 0049e68c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5d0 to 0049e5d7 has its CatchHandler @ 0049e630 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      iVar8 = *(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4);
      bVar3 = abStack_10a[iVar8];
      uVar7 = (decltype(uVar7))CampDataBaseManager_getSkillMaxLv(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
      this_02 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
      if (uVar7 == bVar3) {
                    /* try { // try from 0049e0a0 to 0049e1af has its CatchHandler @ 0049e690 */
        pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
        pSVar16 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(this_02,"camp_btn_skl_list_stsskl02",0x2788,pNVar10);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"03_sel",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"04_none",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar16,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar16,0,false);
        CSprSSBP_StInfoSSAE_SetPos(pSVar16,(float)(iVar19 * 0x254 + 0x156),(float)(local_194 * 0x78 + 0xe8));
        CSprSSBP_StInfoSSAE_BindTouch(pSVar16,-0x125,-0x37,0x125,0x37);
        CSprSSBP_StInfoSSAE_SetGroup(pSVar16,*(int *)(((unsigned char *)self) + 0x60));
        *(undefined2 *)(((unsigned char *)pSVar16) + 5) = 0x101;
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e600 to 0049e607 has its CatchHandler @ 0049e634 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        uVar9 = (decltype(uVar9))CampDataBaseManager_getSkillName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),
                           *(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4));
        CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar16,(char *)0x0,uVar9);
                    /* try { // try from 0049e1b8 to 0049e1f3 has its CatchHandler @ 0049e680 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e608 to 0049e60f has its CatchHandler @ 0049e61c */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FUN_0049f4ac(acStack_80);
        lift_string_lift_string(((lift_string *)frame_190),acStack_80);
        pvVar18 = pvVar13;
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          pvVar18 = (*((void **)((char *)frame_190 + 0x10)));
        }
                    /* try { // try from 0049e208 to 0049e213 has its CatchHandler @ 0049e660 */
        CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar16,(char *)0x1,pvVar18);
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_190 + 0x10))));
        }
        uVar21 = 0;
      }
      else {
                    /* try { // try from 0049e22c to 0049e33b has its CatchHandler @ 0049e690 */
        pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
        pSVar16 = (StInfoSSAE *)
                  CSprSSBP_CreateSSAE(this_02,"camp_btn_skl_list_stsskl01",0x2788,pNVar10);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"03_sel",0);
        CSprSSBP_StInfoSSAE_AddAnime(pSVar16,"04_none",0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar16,1,false);
        CSprSSBP_StInfoSSAE_ChangeAnime(pSVar16,0,false);
        CSprSSBP_StInfoSSAE_SetPos(pSVar16,(float)(iVar19 * 0x254 + 0x156),(float)(local_194 * 0x78 + 0xe8));
        CSprSSBP_StInfoSSAE_BindTouch(pSVar16,-0x125,-0x37,0x125,0x37);
        *(undefined2 *)(((unsigned char *)pSVar16) + 5) = 0x101;
        CSprSSBP_StInfoSSAE_SetGroup(pSVar16,*(int *)(((unsigned char *)self) + 0x60));
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5e0 to 0049e5e7 has its CatchHandler @ 0049e634 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        uVar9 = (decltype(uVar9))CampDataBaseManager_getSkillName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),
                           *(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4));
        iVar8 = (int)(intptr_t)pSVar16;
        CSprSSBP_StInfoSSAE_SetString(iVar8,(char *)0x0,uVar9);
                    /* try { // try from 0049e344 to 0049e37f has its CatchHandler @ 0049e684 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5e8 to 0049e5ef has its CatchHandler @ 0049e628 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FUN_0049f4ac(acStack_80);
        lift_string_lift_string(((lift_string *)frame_190),acStack_80);
        pvVar18 = pvVar13;
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          pvVar18 = (*((void **)((char *)frame_190 + 0x10)));
        }
                    /* try { // try from 0049e394 to 0049e39f has its CatchHandler @ 0049e658 */
        CSprSSBP_StInfoSSAE_SetString(iVar8,(char *)0x1,pvVar18);
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_190 + 0x10))));
        }
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5f0 to 0049e5f7 has its CatchHandler @ 0049e624 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        this_03 = (CampDataBaseManager *)(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
        iVar2 = *(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4);
                    /* try { // try from 0049e3cc to 0049e41f has its CatchHandler @ 0049e688 */
        CampDataBaseManager_getCharaInfo(this_03,*(int *)(((unsigned char *)self) + 0xf0));
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5f8 to 0049e5ff has its CatchHandler @ 0049e620 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        CampDataBaseManager_getSkillNeedCp(this_03,iVar2,(uint)abStack_10a[*(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4)],
                   *(int *)(((unsigned char *)self) + 0xf0));
        FUN_0049f4ac(acStack_80);
        lift_string_lift_string(((lift_string *)frame_190),acStack_80);
        pvVar18 = pvVar13;
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          pvVar18 = (*((void **)((char *)frame_190 + 0x10)));
        }
                    /* try { // try from 0049e434 to 0049e43f has its CatchHandler @ 0049e65c */
        CSprSSBP_StInfoSSAE_SetString(iVar8,(char *)0x2,pvVar18);
        if (((byte)((unsigned char *)frame_190)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_190 + 0x10))));
        }
        uVar21 = 1;
      }
                    /* try { // try from 0049e45c to 0049e463 has its CatchHandler @ 0049e678 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xf0));
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x100) - *(long *)(((unsigned char *)self) + 0xf8) >> 2) <= uVar22) {
                    /* try { // try from 0049e5d8 to 0049e5df has its CatchHandler @ 0049e62c */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      bVar3 = abStack_10a[*(int *)(*(long *)(((unsigned char *)self) + 0xf8) + uVar22 * 4)];
                    /* try { // try from 0049e484 to 0049e51b has its CatchHandler @ 0049e690 */
      CSprSSBP_StInfoSSAE_SetPrio(pSVar16,0x2788);
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 200),pSVar16);
      puVar12 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      if (puVar12 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
        pvVar18 = *(void **)(((unsigned char *)self) + 0xb0);
        __n = (long)puVar12 - (long)pvVar18;
        uVar1 = ((long)__n >> 3) * -0x5555555555555555 + 1;
        if (0xaaaaaaaaaaaaaaa < uVar1) {
                    /* try { // try from 0049e610 to 0049e617 has its CatchHandler @ 0049e634 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar14 = (long)*(undefined8 **)(((unsigned char *)self) + 0xc0) - (long)pvVar18 >> 3;
        uVar22 = 0xaaaaaaaaaaaaaaa;
        if ((ulong)(lVar14 * -0x5555555555555555) < 0x555555555555555) {
          uVar15 = lVar14 * 0x5555555555555556;
          uVar22 = uVar1;
          if (uVar1 <= uVar15) {
            uVar22 = uVar15;
          }
          if (uVar22 != 0) goto LAB_0049e510;
          pvVar11 = (void *)0x0;
        }
        else {
LAB_0049e510:
          pvVar11 = (decltype(pvVar11))lift_new(uVar22 * 0x18);
        }
        puVar12 = (undefined8 *)((long)pvVar11 + ((long)__n >> 3) * 8);
        *puVar12 = (undefined8)(pSVar16);
        *(undefined1 *)(puVar12 + 2) = uVar21;
        *(undefined4 *)(puVar12 + 1) = uVar6;
        *(uint *)((long)puVar12 + 0xc) = (uint)bVar3;
        *(uint *)((long)puVar12 + 0x14) = CONCAT31(uStack_174,(*(uint8_t *)((char *)&uStack_178 + 3)));
        *(undefined4 *)((long)puVar12 + 0x11) = uStack_178;
        if (0 < (long)__n) {
          memcpy((void *)((long)puVar12 - __n),pvVar18,__n);
        }
        *(void **)(((unsigned char *)self) + 0xb0) = (void *)((long)puVar12 - __n);
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar12 + 3;
        *(void **)(((unsigned char *)self) + 0xc0) = (void *)((long)pvVar11 + uVar22 * 0x18);
        if (pvVar18 != (void *)0x0) {
          lift_delete(pvVar18);
        }
      }
      else {
        *puVar12 = (undefined8)(pSVar16);
        *(undefined1 *)(puVar12 + 2) = uVar21;
        *(undefined4 *)(puVar12 + 1) = uVar6;
        *(uint *)((long)puVar12 + 0xc) = (uint)bVar3;
        *(uint *)((long)puVar12 + 0x14) = CONCAT31(uStack_174,(*(uint8_t *)((char *)&uStack_178 + 3)));
        *(undefined4 *)((long)puVar12 + 0x11) = uStack_178;
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar12 + 3;
      }
      lVar14 = *(long *)(((unsigned char *)self) + 0xf8);
      if (iVar19 == 1) {
        local_194 = local_194 + 1;
        iVar19 = 0;
      }
      else {
        iVar19 = iVar19 + 1;
      }
      uVar1 = (ulong)((int)uVar20 + 1);
      uVar22 = uVar20;
    } while (uVar20 < (ulong)(*(long *)(((unsigned char *)self) + 0x100) - lVar14 >> 2));
  }
                    /* try { // try from 0049e58c to 0049e593 has its CatchHandler @ 0049e64c */
  ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 200),0x10);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar4 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateSkillGet_CMenuCampCharaStateSkillGet(0x39dc38UL, (void *)static_cast<void (*)(CMenuCampCharaStateSkillGet *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateSkillGet_CMenuCampCharaStateSkillGet));
