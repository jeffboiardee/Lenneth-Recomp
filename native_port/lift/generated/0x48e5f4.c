#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long FUN_0048f430(...);
// CMenuCampCharaStateSkillChange @ 0x48e5f4

/* CMenuCampCharaStateSkillChange_CMenuCampCharaStateSkillChange(CMenuCampMain*,
   CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateSkillChange_CMenuCampCharaStateSkillChange(CMenuCampCharaStateSkillChange *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  bool bVar1;
  void *pvVar2;
  void *pvVar3;
  undefined8 *puVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  long lVar8;
  undefined *puVar9;
  undefined4 uVar10;
  ScrollModule *this_00;
  undefined8 uVar11;
  Node *pNVar12;
  ulong uVar13;
  void
  *this_01;
  undefined8 *puVar14;
  ulong uVar15;
  CSSBPManager *this_02;
  StInfoSSAE *pSVar16;
  undefined8 uVar17;
  CSprSSBP *pCVar18;
  ulong uVar19;
  long lVar20;
  uint uVar21;
  int iVar22;
  int iVar23;
  float fVar24;
    alignas(8) unsigned char frame_1a8[0x18];
  StInfoSSAE *local_190;
  undefined4 uStack_188;
  uint uStack_184;
  char acStack_11a [48];
  byte local_ea [90];
  char acStack_90 [16];
  long local_80;
  
  lVar8 = tpidr_el0;
  local_80 = *(long *)(lVar8 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  pvVar2 = (void *)(((unsigned char *)self) + 0xd8);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc5388) + 0x10;
  this_01 = (void
             *)(((unsigned char *)self) + 0xc0);
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)this_01 = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa8) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
                    /* try { // try from 0048e660 to 0048e667 has its CatchHandler @ 0048ee70 */
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 0048e66c to 0048e69f has its CatchHandler @ 0048ee4c */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x2788,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xf0) = this_00;
                    /* try { // try from 0048e6a4 to 0048e6cb has its CatchHandler @ 0048ee70 */
  ScrollModule_addScrollBar(this_00,0x2788,0.0);
  puVar9 = (decltype(puVar9))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0048e6d0 to 0048e6d3 has its CatchHandler @ 0048ee3c */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar9 = this_02;
  }
                    /* try { // try from 0048e6d8 to 0048e717 has its CatchHandler @ 0048ee70 */
  uVar10 = (decltype(uVar10))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar10;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateSkillChangePosTbl_00bc2fb0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),5,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0048e724 to 0048e7a3 has its CatchHandler @ 0048ee64 */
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
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2f;
                    /* try { // try from 0048e7ac to 0048e803 has its CatchHandler @ 0048ee70 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Skill_Change");
  pSVar16 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xb0) = pSVar16;
  fVar24 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar16,fVar24,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xb0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2788);
  iVar5 = *(int *)(*(long *)(((unsigned char *)self) + 0x70) + 0x1a4);
                    /* try { // try from 0048e814 to 0048e88b has its CatchHandler @ 0048ee68 */
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),iVar5 + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2779);
  uVar17 = *(undefined8 *)(((unsigned char *)self) + 0x88);
  uVar11 = (decltype(uVar11))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
  CSprSSBP_StInfoSSAE_SetString((int)uVar17,(char *)0x0,uVar11);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x88),(char *)0x2,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes1_00bc3390, 0, 8));
  uVar7 = *(uint *)(*(long *)(((unsigned char *)self) + 0x70) + 0x1ac);
  if (uVar7 < 2) {
                    /* try { // try from 0048e8a0 to 0048e8ef has its CatchHandler @ 0048ee40 */
    CampDataBaseManager_getStudyAndStudyAbleSkillNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5,0,pvVar2);
  }
  else if (uVar7 == 3) {
    CampDataBaseManager_getStudyAndStudyAbleSkillNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5,2,pvVar2);
  }
  else if (uVar7 == 2) {
    CampDataBaseManager_getStudyAndStudyAbleSkillNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5,1,pvVar2);
  }
  pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 0048e8fc to 0048e957 has its CatchHandler @ 0048ee6c */
  pNVar12 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
  pSVar16 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_skl_remov",0x2788,pNVar12);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xb8) = pSVar16;
  CSprSSBP_StInfoSSAE_SetPrio(pSVar16,0x14);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),"01_wait",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),"02_tap",0);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
                    /* try { // try from 0048e95c to 0048e96b has its CatchHandler @ 0048ee48 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
  bVar6 = local_ea[(int)uVar7];
  if (bVar6 == 0) {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),false);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xb8) + 5) = 0;
  }
  else {
                    /* try { // try from 0048e984 to 0048e9eb has its CatchHandler @ 0048ee6c */
    CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),342.0,232.0);
    CSprSSBP_StInfoSSAE_BindTouch(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),-0x125,-0x37,0x125,0x37);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0,false);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xb8) + 5) = 0x101;
  }
  uVar21 = (uint)(bVar6 != 0);
  if (*(long *)(((unsigned char *)self) + 0xe0) != *(long *)(((unsigned char *)self) + 0xd8)) {
    iVar22 = 0;
    iVar23 = 0;
    uVar15 = 0;
    uVar19 = 1;
    do {
                    /* try { // try from 0048ea5c to 0048ea67 has its CatchHandler @ 0048ee8c */
      CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
      lVar20 = *(long *)(((unsigned char *)self) + 0xd8);
      uVar13 = *(long *)(((unsigned char *)self) + 0xe0) - lVar20 >> 2;
      if (uVar13 <= uVar15) {
                    /* try { // try from 0048eddc to 0048ede3 has its CatchHandler @ 0048ee34 */
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      if (acStack_11a[*(int *)(lVar20 + uVar15 * 4)] != '\0') {
        uStack_188 = *(undefined4 *)(lVar20 + uVar15 * 4);
        pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 0048eaa4 to 0048eb87 has its CatchHandler @ 0048ee94 */
        pNVar12 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
        local_190 = (StInfoSSAE *)
                    CSprSSBP_CreateSSAE(pCVar18,"camp_btn_skl_list_chg",0x2788,pNVar12);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"01_wait",0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"02_tap",0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"03_sel",0);
        CSprSSBP_StInfoSSAE_AddAnime(local_190,"04_none",0);
        CSprSSBP_StInfoSSAE_SetPos(local_190,(float)(int)(uVar21 * 0x254 + 0x156),(float)(iVar23 * 0x78 + 0xe8));
        CSprSSBP_StInfoSSAE_BindTouch(local_190,-0x125,-0x37,0x125,0x37);
        CSprSSBP_StInfoSSAE_ChangeAnime(local_190,0,false);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_190,1,false);
        *(undefined2 *)(((unsigned char *)local_190) + 5) = 0x101;
        CSprSSBP_StInfoSSAE_SetGroup(local_190,*(int *)(((unsigned char *)self) + 0x60));
        uStack_184 = CONCAT31(lift_load(&uStack_184, 1, 3),1);
        if (uVar7 == 1) {
                    /* try { // try from 0048ebfc to 0048ec07 has its CatchHandler @ 0048ee5c */
          CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
          if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar15) {
                    /* try { // try from 0048ee1c to 0048ee23 has its CatchHandler @ 0048ee28 */
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          if (*(uint *)(*(long *)(((unsigned char *)self) + 0xd8) + uVar15 * 4) == (uint)local_ea[0]) {
            uStack_184 = uStack_184 & 0xffffff00;
                    /* try { // try from 0048ec30 to 0048ecc7 has its CatchHandler @ 0048ee94 */
            CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_190,3,false);
            CSprSSBP_StInfoSSAE_ChangeAnime(local_190,3,false);
          }
        }
        else if (uVar7 == 0) {
                    /* try { // try from 0048eba4 to 0048ebaf has its CatchHandler @ 0048ee60 */
          CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
          if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar15) {
                    /* try { // try from 0048ee14 to 0048ee1b has its CatchHandler @ 0048ee2c */
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          if (*(uint *)(*(long *)(((unsigned char *)self) + 0xd8) + uVar15 * 4) == (uint)local_ea[1]) {
            uStack_184 = uStack_184 & 0xffffff00;
                    /* try { // try from 0048ebd8 to 0048ebf3 has its CatchHandler @ 0048ee94 */
            CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_190,3,false);
            CSprSSBP_StInfoSSAE_ChangeAnime(local_190,3,false);
          }
        }
        puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 200));
        if (puVar4 == *(undefined8 **)(((unsigned char *)self) + 0xd0)) {
          lift_vector_push_back<CMenuCampCharaStateSkillChange::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)&local_190);
          puVar14 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 200));
        }
        else {
          puVar14 = (undefined8 *)(puVar4 + 2);
          puVar4[1] = (undefined8)(CONCAT44(uStack_184,uStack_188));
          *puVar4 = (undefined8)(local_190);
          *(undefined8 **)(((unsigned char *)self) + 200) = puVar14;
        }
        uVar13 = (ulong)iVar22;
        if ((ulong)((long)puVar14 - *(long *)this_01 >> 4) <= uVar13) {
                    /* try { // try from 0048ede4 to 0048edfb has its CatchHandler @ 0048ee38 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar15) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        lVar20 = uVar13 * 0x10;
        uVar17 = *(undefined8 *)(*(long *)this_01 + lVar20);
        uVar11 = (decltype(uVar11))CampDataBaseManager_getSkillName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),
                            *(int *)(*(long *)(((unsigned char *)self) + 0xd8) + uVar15 * 4));
        CSprSSBP_StInfoSSAE_SetString((int)uVar17,(char *)0x0,uVar11);
        if ((ulong)(*(long *)(((unsigned char *)self) + 200) - *(long *)(((unsigned char *)self) + 0xc0) >> 4) <= uVar13) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        uVar11 = *(undefined8 *)(*(long *)(((unsigned char *)self) + 0xc0) + lVar20);
                    /* try { // try from 0048ece0 to 0048ed1f has its CatchHandler @ 0048ee90 */
        CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar5);
        if ((ulong)(*(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2) <= uVar15) {
                    /* try { // try from 0048edfc to 0048ee03 has its CatchHandler @ 0048ee30 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        FUN_0048f430(acStack_90);
        lift_string_lift_string(((lift_string *)frame_1a8),acStack_90);
        pvVar3 = (void *)((ulong)((lift_string *)frame_1a8) | 1);
        if (((byte)((unsigned char *)frame_1a8)[0] & 1) != 0) {
          pvVar3 = (*((void **)((char *)frame_1a8 + 0x10)));
        }
                    /* try { // try from 0048ed34 to 0048ed3f has its CatchHandler @ 0048ee74 */
        CSprSSBP_StInfoSSAE_SetString((int)uVar11,(char *)0x1,pvVar3);
        if (((byte)((unsigned char *)frame_1a8)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_1a8 + 0x10))));
        }
        if ((ulong)(*(long *)(((unsigned char *)self) + 200) - *(long *)(((unsigned char *)self) + 0xc0) >> 4) <= uVar13) {
                    /* try { // try from 0048ee04 to 0048ee13 has its CatchHandler @ 0048ee38 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
                    /* try { // try from 0048ed68 to 0048ed8b has its CatchHandler @ 0048ee94 */
        FLabel_addPositionX(*(FLabel **)(*(long *)(*(long *)(((unsigned char *)self) + 0xc0) + lVar20) + 0x928),-14.0)
        ;
        if ((ulong)(*(long *)(((unsigned char *)self) + 200) - *(long *)(((unsigned char *)self) + 0xc0) >> 4) <= uVar13) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xf0),*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0xc0) + lVar20)
                  );
        iVar22 = iVar22 + 1;
        if (uVar21 == 1) {
          iVar23 = iVar23 + 1;
          uVar21 = 0;
        }
        else {
          uVar21 = uVar21 + 1;
        }
        uVar13 = *(long *)(((unsigned char *)self) + 0xe0) - *(long *)(((unsigned char *)self) + 0xd8) >> 2;
      }
      bVar1 = uVar19 < uVar13;
      uVar15 = uVar19;
      uVar19 = (ulong)((int)uVar19 + 1);
    } while (bVar1);
  }
                    /* try { // try from 0048ed94 to 0048ed9b has its CatchHandler @ 0048ee44 */
  ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 0xf0),0x10);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar8 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateSkillChange_CMenuCampCharaStateSkillChange(0x38e5f4UL, (void *)static_cast<void (*)(CMenuCampCharaStateSkillChange *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateSkillChange_CMenuCampCharaStateSkillChange));
