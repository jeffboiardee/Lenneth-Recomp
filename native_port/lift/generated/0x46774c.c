#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long FUN_00468658(...);
// CMenuCampCharaStateSkillAuto @ 0x46774c

/* CMenuCampCharaStateSkillAuto_CMenuCampCharaStateSkillAuto(CMenuCampMain*, CampDataBaseManager*)
    */

void __thiscall
CMenuCampCharaStateSkillAuto_CMenuCampCharaStateSkillAuto(CMenuCampCharaStateSkillAuto *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  undefined *puVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  ScrollModule *this_00;
  undefined8 uVar8;
  Node *pNVar9;
  void *pvVar10;
  undefined8 *puVar11;
  long lVar12;
  ulong uVar13;
  CMenuCampCharaStateSkillAuto *pCVar14;
  ulong uVar15;
  undefined8 *puVar16;
  StInfoSSAE *pSVar17;
  undefined8 uVar18;
  CSprSSBP *this_01;
  int iVar19;
  CSSBPManager *this_02;
  void *pvVar20;
  size_t __n;
  ulong uVar21;
  int iVar22;
  int iVar23;
  float fVar24;
    alignas(8) unsigned char frame_1a0[0x18];
  undefined4 uStack_188;
  undefined3 uStack_184;
    alignas(8) unsigned char frame_180[0x18];
  char acStack_90 [16];
  long local_80;
  
  lVar3 = tpidr_el0;
  local_80 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bbff20, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined **)self = puVar4 + 0x10;
  pCVar14 = (CMenuCampCharaStateSkillAuto *)(((unsigned char *)self) + 0xb0);
  *(undefined8 *)pCVar14 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa8) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x32;
                    /* try { // try from 004677c0 to 004677d7 has its CatchHandler @ 00467f24 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Skill_Auto");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 004677dc to 0046780f has its CatchHandler @ 00467ed8 */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x2788,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 200) = this_00;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
                    /* try { // try from 00467824 to 0046782b has its CatchHandler @ 00467f24 */
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00467830 to 00467833 has its CatchHandler @ 00467ec0 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar4 = this_02;
  }
                    /* try { // try from 00467838 to 00467877 has its CatchHandler @ 00467f24 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateSkillAutoPosTbl_00bc5808, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),5,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00467884 to 00467903 has its CatchHandler @ 00467ef4 */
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
  pSVar17 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xa0) = pSVar17;
                    /* try { // try from 0046790c to 004679c7 has its CatchHandler @ 00467f24 */
  fVar24 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar17,fVar24,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2788);
  iVar22 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  *(int *)(((unsigned char *)self) + 0xd0) = iVar22;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),iVar22 + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2779);
  uVar5 = (decltype(uVar5))CampDataBaseManager_getUseabelAutoItemPoint(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xd0));
  uVar18 = *(undefined8 *)(((unsigned char *)self) + 0x88);
  *(undefined4 *)(((unsigned char *)self) + 0xd4) = uVar5;
  uVar8 = (decltype(uVar8))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xd0));
  CSprSSBP_StInfoSSAE_SetString((int)uVar18,(char *)0x0,uVar8);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x8d8),-14.0,3.0);
  uVar8 = *(undefined8 *)(((unsigned char *)self) + 0x88);
                    /* try { // try from 004679d0 to 004679e7 has its CatchHandler @ 00467ef0 */
  FUN_00468658(acStack_90);
  lift_string_lift_string(((lift_string *)frame_180),acStack_90);
  pvVar20 = (void *)((ulong)((lift_string *)frame_180) | 1);
  if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
    pvVar20 = (*((void **)((char *)frame_180 + 0x10)));
  }
                    /* try { // try from 004679fc to 00467a07 has its CatchHandler @ 00467ec4 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar8,(char *)0x1,pvVar20);
  if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_180 + 0x10))));
  }
                    /* try { // try from 00467a1c to 00467a3f has its CatchHandler @ 00467f24 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x277b);
  FLabel_setVisible(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x978),false);
  CampDataBaseManager_getAutoItemDataSet(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(void *)(((unsigned char *)self) + 0xd8));
  if (*(long *)(((unsigned char *)self) + 0xe0) != *(long *)(((unsigned char *)self) + 0xd8)) {
    uVar21 = 0;
    iVar22 = 0;
    iVar23 = 0;
    do {
      this_01 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00467a84 to 00467b43 has its CatchHandler @ 00467f44 */
      pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 200));
      pSVar17 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_01,"camp_btn_skl_list_item",0x2788,pNVar9);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar17,"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar17,"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar17,"03_sel",0);
      CSprSSBP_StInfoSSAE_AddAnime(pSVar17,"04_none",0);
      CSprSSBP_StInfoSSAE_SetPos(pSVar17,(float)(iVar23 * 0x254 + 0x156),(float)(iVar22 * 0x7d + 0xe8));
      CSprSSBP_StInfoSSAE_BindTouch(pSVar17,-0x125,-0x37,0x125,0x37);
      *(undefined2 *)(((unsigned char *)pSVar17) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetGroup(pSVar17,*(int *)(((unsigned char *)self) + 0x60));
      if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar21) {
                    /* try { // try from 00467e9c to 00467ea3 has its CatchHandler @ 00467eb8 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      iVar2 = *(int *)(*(long *)(((unsigned char *)self) + 0xd8) + uVar21 * 4);
                    /* try { // try from 00467b5c to 00467b7f has its CatchHandler @ 00467f3c */
      uVar8 = (decltype(uVar8))CampDataBaseManager_getItemName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar2);
      iVar6 = (int)(intptr_t)pSVar17;
      CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x0,uVar8);
      FLabel_addPositionY(*(FLabel **)(((unsigned char *)pSVar17) + 0x928),1.0);
      iVar19 = 1;
      do {
        if (iVar19 == 0x265) {
                    /* try { // try from 00467c30 to 00467c7b has its CatchHandler @ 00467f40 */
          CSprSSBP_StInfoSSAE_ChangeAnime(pSVar17,0,false);
          CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar17,1,false);
          CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x1,"0");
          goto LAB_00467c64;
        }
                    /* try { // try from 00467b90 to 00467b97 has its CatchHandler @ 00467f48 */
        iVar7 = CampDataBaseManager_getItemID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar19);
        if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar21) {
                    /* try { // try from 00467e94 to 00467e9b has its CatchHandler @ 00467ebc */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        iVar19 = iVar19 + 1;
      } while (iVar7 != *(int *)(*(long *)(((unsigned char *)self) + 0xd8) + uVar21 * 4));
                    /* try { // try from 00467bb8 to 00467bd7 has its CatchHandler @ 00467f40 */
      CSprSSBP_StInfoSSAE_ChangeAnime(pSVar17,0,false);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar17,1,false);
                    /* try { // try from 00467bdc to 00467bfb has its CatchHandler @ 00467f34 */
      CampDataBaseManager_getItemNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar2);
      FUN_00468658(acStack_90);
      lift_string_lift_string(((lift_string *)frame_180),acStack_90);
      pvVar20 = (void *)((ulong)((lift_string *)frame_180) | 1);
      if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
        pvVar20 = (*((void **)((char *)frame_180 + 0x10)));
      }
                    /* try { // try from 00467c10 to 00467c1b has its CatchHandler @ 00467ef8 */
      CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x1,pvVar20);
      if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_180 + 0x10))));
      }
LAB_00467c64:
      FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar17) + 0x928),14.0);
      FLabel_addPositionX(*(FLabel **)(((unsigned char *)pSVar17) + 0x978),14.0);
                    /* try { // try from 00467c84 to 00467cab has its CatchHandler @ 00467f38 */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xd0));
      FUN_00468658(acStack_90);
      lift_string_lift_string(((lift_string *)frame_1a0),acStack_90);
      pvVar20 = (void *)((ulong)((lift_string *)frame_1a0) | 1);
      if (((byte)((unsigned char *)frame_1a0)[0] & 1) != 0) {
        pvVar20 = (*((void **)((char *)frame_1a0 + 0x10)));
      }
                    /* try { // try from 00467cc0 to 00467ccb has its CatchHandler @ 00467f0c */
      CSprSSBP_StInfoSSAE_SetString(iVar6,(char *)0x2,pvVar20);
      if (((byte)((unsigned char *)frame_1a0)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_1a0 + 0x10))));
      }
      puVar11 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      iVar19 = (int)uVar21;
      if (puVar11 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
        pvVar20 = *(void **)pCVar14;
        __n = (long)puVar11 - (long)pvVar20;
        uVar1 = ((long)__n >> 3) * -0x5555555555555555 + 1;
        if (0xaaaaaaaaaaaaaaa < uVar1) {
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar12 = (long)*(undefined8 **)(((unsigned char *)self) + 0xc0) - (long)pvVar20 >> 3;
        uVar15 = 0xaaaaaaaaaaaaaaa;
        if ((ulong)(lVar12 * -0x5555555555555555) < 0x555555555555555) {
          uVar13 = lVar12 * 0x5555555555555556;
          uVar15 = uVar1;
          if (uVar1 <= uVar13) {
            uVar15 = uVar13;
          }
          if (uVar15 != 0) goto LAB_00467d7c;
          pvVar10 = (void *)0x0;
        }
        else {
LAB_00467d7c:
                    /* try { // try from 00467d84 to 00467d87 has its CatchHandler @ 00467f40 */
          pvVar10 = (decltype(pvVar10))lift_new(uVar15 * 0x18);
        }
        puVar11 = (undefined8 *)((long)pvVar10 + ((long)__n >> 3) * 8);
        *puVar11 = (undefined8)(pSVar17);
        *(int *)(puVar11 + 1) = iVar2;
        *(int *)((long)puVar11 + 0xc) = iVar19;
        *(undefined1 *)(puVar11 + 2) = 1;
        puVar16 = (undefined8 *)(puVar11 + 3);
        *(uint *)((long)puVar11 + 0x14) = CONCAT31(uStack_184,(*(uint8_t *)((char *)&uStack_188 + 3)));
        *(undefined4 *)((long)puVar11 + 0x11) = uStack_188;
        if (0 < (long)__n) {
          memcpy((void *)((long)puVar11 - __n),pvVar20,__n);
        }
        *(void **)(((unsigned char *)self) + 0xb0) = (void *)((long)puVar11 - __n);
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar16;
        *(void **)(((unsigned char *)self) + 0xc0) = (void *)((long)pvVar10 + uVar15 * 0x18);
        if (pvVar20 != (void *)0x0) {
          lift_delete(pvVar20);
          puVar16 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
        }
      }
      else {
        *puVar11 = (undefined8)(pSVar17);
        *(int *)(puVar11 + 1) = iVar2;
        *(int *)((long)puVar11 + 0xc) = iVar19;
        *(undefined1 *)(puVar11 + 2) = 1;
        puVar16 = (undefined8 *)(puVar11 + 3);
        *(uint *)((long)puVar11 + 0x14) = CONCAT31(uStack_184,(*(uint8_t *)((char *)&uStack_188 + 3)));
        *(undefined4 *)((long)puVar11 + 0x11) = uStack_188;
        *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar16;
      }
      if ((ulong)(((long)puVar16 - *(long *)pCVar14 >> 3) * -0x5555555555555555) <= uVar21) {
                    /* try { // try from 00467ea4 to 00467eb3 has its CatchHandler @ 00467ebc */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
                    /* try { // try from 00467e20 to 00467e23 has its CatchHandler @ 00467f40 */
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 200),*(StInfoSSAE **)(*(long *)((unsigned char *)pCVar14) + uVar21 * 0x18));
      uVar21 = (ulong)(iVar19 + 1);
      if (iVar23 == 1) {
        iVar22 = iVar22 + 1;
        iVar23 = 0;
      }
      else {
        iVar23 = iVar23 + 1;
      }
    } while (uVar21 < (ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2));
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar3 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateSkillAuto_CMenuCampCharaStateSkillAuto(0x36774cUL, (void *)static_cast<void (*)(CMenuCampCharaStateSkillAuto *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateSkillAuto_CMenuCampCharaStateSkillAuto));
