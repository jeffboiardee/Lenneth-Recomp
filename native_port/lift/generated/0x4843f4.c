#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaStateSkill @ 0x4843f4

/* CMenuCampCharaStateSkill_CMenuCampCharaStateSkill(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateSkill_CMenuCampCharaStateSkill(CMenuCampCharaStateSkill *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *this_00;
  int *piVar1;
  long lVar2;
  undefined *puVar3;
  undefined4 uVar4;
  StInfoSSAE *pSVar5;
  int iVar6;
  CSSBPManager *this_01;
  long lVar7;
  float fVar8;
  int local_148 [54];
  char local_6f;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc2228, 0, 8);
  this_00 = (void *)(((unsigned char *)self) + 0x108);
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined **)self = puVar3 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x198) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x19c) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1a4) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2e;
                    /* try { // try from 0048446c to 00484493 has its CatchHandler @ 0048487c */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Skill");
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00484498 to 0048449b has its CatchHandler @ 0048485c */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar3 = this_01;
  }
                    /* try { // try from 004844a0 to 004844e3 has its CatchHandler @ 0048487c */
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(this_01);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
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
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateSkillPosTbl_00bc53d8, 0, 8)
             ,(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x12,(void *)0x0,(StAutoBindOption *)0x0);
  lVar7 = 0x78;
  pSVar5 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  while( true ) {
    if (pSVar5 != (StInfoSSAE *)0x0) {
                    /* try { // try from 00484508 to 00484517 has its CatchHandler @ 00484884 */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar5,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + lVar7),0x2711);
    }
    lVar7 = lVar7 + 8;
    if (lVar7 == 0x108) break;
    pSVar5 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar7));
  }
  pSVar5 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x138) = pSVar5;
                    /* try { // try from 00484524 to 0048466b has its CatchHandler @ 0048487c */
  fVar8 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar5,fVar8,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x138) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x140) = *(StInfoSSAE **)(((unsigned char *)self) + 0xd8);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x140) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),1,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x148) = *(StInfoSSAE **)(((unsigned char *)self) + 0xe0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x148) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),1,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x150) = *(StInfoSSAE **)(((unsigned char *)self) + 0xe8);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x150) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),1,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x188) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x188) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x188),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x188),2,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 400) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 400) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 400),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 400),0,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),0x2779);
                    /* try { // try from 00484670 to 0048474b has its CatchHandler @ 00484874 */
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if (local_148[0] != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x110));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x118)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar1 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x110) = piVar1 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if (local_148[0] != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x110));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x118)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar1 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x110) = piVar1 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if (local_148[0] != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x110));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x118)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar1 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x110) = piVar1 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if (local_148[0] != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x110));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x118)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar1 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x110) = piVar1 + 1;
    }
  }
                    /* try { // try from 00484754 to 004847b7 has its CatchHandler @ 0048487c */
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xb8) + 0x928),-14.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xc0) + 0x928),-14.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 200) + 0x928),-14.0);
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xd0) + 0x928),-14.0);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xf0) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xf0),(char *)0x2,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes1_00bc3390, 0, 8));
  iVar6 = 1;
  do {
                    /* try { // try from 004847d8 to 004847e3 has its CatchHandler @ 00484880 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar6);
    if (local_6f == '\x01') {
      piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x110));
      local_148[0] = iVar6;
      if (piVar1 < *(int **)(((unsigned char *)self) + 0x118)) {
        *piVar1 = iVar6;
        *(int **)(((unsigned char *)self) + 0x110) = piVar1 + 1;
      }
      else {
                    /* try { // try from 00484800 to 0048480b has its CatchHandler @ 00484878 */
        lift_vector_push_back<int>(this_00,local_148);
      }
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 != 0x1a);
  *(undefined4 *)(((unsigned char *)self) + 0x120) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
                    /* try { // try from 00484818 to 0048481f has its CatchHandler @ 0048487c */
  CMenuCampCharaStateSkill_setSkillData(self);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x130) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateSkill_CMenuCampCharaStateSkill(0x3843f4UL, (void *)static_cast<void (*)(CMenuCampCharaStateSkill *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateSkill_CMenuCampCharaStateSkill));
