#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0048fcd0(...);
// CMenuCampCharaStateSkillSelect @ 0x48f5d0

/* CMenuCampCharaStateSkillSelect_CMenuCampCharaStateSkillSelect(CMenuCampMain*,
   CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateSkillSelect_CMenuCampCharaStateSkillSelect(CMenuCampCharaStateSkillSelect *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *pvVar1;
  int iVar2;
  long lVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  StInfoSSAE *this_00;
  CSSBPManager *this_01;
  undefined8 uVar7;
  float fVar8;
    alignas(8) unsigned char frame_160[0x18];
  char acStack_58 [16];
  long local_48;
  
  lVar3 = tpidr_el0;
  local_48 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc2b18, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x31;
  *(undefined **)self = puVar4 + 0x10;
                    /* try { // try from 0048f618 to 0048f63f has its CatchHandler @ 0048f9b8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Skill_Select");
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0048f644 to 0048f647 has its CatchHandler @ 0048f990 */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar4 = this_01;
  }
                    /* try { // try from 0048f64c to 0048f68b has its CatchHandler @ 0048f9b8 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(this_01);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateSkillSelectPosTbl_00bc2eb0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),9,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0048f698 to 0048f787 has its CatchHandler @ 0048f9bc */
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
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2711);
  }
  iVar2 = *(int *)(((unsigned char *)param_1) + 0x1a4);
                    /* try { // try from 0048f794 to 0048f7e7 has its CatchHandler @ 0048f9c0 */
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),iVar2 + -1,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2779);
  uVar7 = *(undefined8 *)(((unsigned char *)self) + 0xa8);
  uVar6 = (decltype(uVar6))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar2);
  CSprSSBP_StInfoSSAE_SetString((int)uVar7,(char *)0x0,uVar6);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa8) + 0x8d8),-14.0,3.0);
  uVar6 = *(undefined8 *)(((unsigned char *)self) + 0xa8);
                    /* try { // try from 0048f7f0 to 0048f817 has its CatchHandler @ 0048f9b4 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar2);
  FUN_0048fcd0(acStack_58);
  lift_string_lift_string(((lift_string *)frame_160),acStack_58);
  pvVar1 = (void *)((ulong)((lift_string *)frame_160) | 1);
  if (((byte)((unsigned char *)frame_160)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_160 + 0x10)));
  }
                    /* try { // try from 0048f82c to 0048f837 has its CatchHandler @ 0048f99c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar6,(char *)0x1,pvVar1);
  if (((byte)((unsigned char *)frame_160)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_160 + 0x10))));
  }
                    /* try { // try from 0048f84c to 0048f95b has its CatchHandler @ 0048f9c0 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x277b);
  FLabel_setVisible(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa8) + 0x978),false);
  this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xc0) = this_00;
  fVar8 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_00,fVar8,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xc0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  *(long *)(((unsigned char *)self) + 200) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  *(long *)(((unsigned char *)self) + 0xd0) = *(long *)(((unsigned char *)self) + 0x90);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
  *(long *)(((unsigned char *)self) + 0xd8) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  *(long *)(((unsigned char *)self) + 0xe0) = *(long *)(((unsigned char *)self) + 0xa0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2788);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar3 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateSkillSelect_CMenuCampCharaStateSkillSelect(0x38f5d0UL, (void *)static_cast<void (*)(CMenuCampCharaStateSkillSelect *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateSkillSelect_CMenuCampCharaStateSkillSelect));
