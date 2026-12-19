#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaState @ 0x46c680

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuCampCharaState_CMenuCampCharaState(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaState_CMenuCampCharaState(CMenuCampCharaState *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *this_00;
  CMenuCampCharaState *pCVar1;
  int *piVar2;
  long lVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined4 uVar6;
  StInfoSSAE *pSVar7;
  int iVar8;
  CSSBPManager *this_01;
  long lVar9;
  float fVar10;
  int local_148 [54];
  char local_6f;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc0dd0, 0, 8);
  this_00 = (void *)(((unsigned char *)self) + 0x120);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x118) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined **)self = puVar5 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x180) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x184) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1a8) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2d;
                    /* try { // try from 0046c6f4 to 0046c71b has its CatchHandler @ 0046ce04 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State");
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0046c720 to 0046c723 has its CatchHandler @ 0046cddc */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar5 = this_01;
  }
                    /* try { // try from 0046c728 to 0046c76f has its CatchHandler @ 0046ce04 */
  uVar6 = (decltype(uVar6))CSSBPManager_CreateGroup(this_01);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar6;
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
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaStatePosTbl_00bc43e8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),0x11,(void *)0x0,(StAutoBindOption *)0x0);
  lVar9 = 0x78;
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  while( true ) {
    if (pSVar7 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0046c794 to 0046c7a3 has its CatchHandler @ 0046ce00 */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + lVar9),0x2711);
    }
    lVar9 = lVar9 + 8;
    if (lVar9 == 0x100) break;
    pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar9));
  }
  uVar6 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x70) + 0x1a4);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x140) = *(StInfoSSAE **)(((unsigned char *)self) + 0x78);
  *(undefined4 *)(((unsigned char *)self) + 0x138) = uVar6;
                    /* try { // try from 0046c7b8 to 0046cc4f has its CatchHandler @ 0046ce04 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2788);
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x140));
  fVar10 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar7,fVar10,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x140) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x148) = *(StInfoSSAE **)(((unsigned char *)self) + 0x80);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x148) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x160) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x160) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x150) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x150) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x158) = *(StInfoSSAE **)(((unsigned char *)self) + 0x98);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),1,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x158) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x168) = *(StInfoSSAE **)(((unsigned char *)self) + 0xa8);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2788);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),0,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x170) = *(StInfoSSAE **)(((unsigned char *)self) + 0xb8);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x170),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x170),2,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x170) + 5) = 0x101;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x178) = *(StInfoSSAE **)(((unsigned char *)self) + 0xb0);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2788);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x178),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x178),0,false);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x178) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 200),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),0x2788);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),0x277a);
  pSVar7 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),"camp_sts_chara",0x2779,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 400) = pSVar7;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"00",0);
  pCVar1 = (CMenuCampCharaState *)(((unsigned char *)self) + 400);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"01",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"02",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"03",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"04",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"05",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"06",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"07",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"08",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"09",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"10",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"11",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"12",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"13",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"14",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"15",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"16",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"17",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"18",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"19",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"20",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"21",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"22",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"23",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)pCVar1,"24",0);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 400),*(int *)(((unsigned char *)self) + 0x138) + -1,false);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)pCVar1,640.0,360.0);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 400),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)pCVar1,false);
  *(undefined8 *)(((unsigned char *)self) + 0x198) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x11c) = 0;
  CMenuCampCharaState_changeStateInfo(self,0);
  uVar4 = (decltype(uVar4))lift_load(&_DAT_009e4160, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x108) = lift_load(&_UNK_009e4168, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x100) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0xbf800000bf800000;
                    /* try { // try from 0046cc6c to 0046cd4b has its CatchHandler @ 0046cdf4 */
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if (local_148[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x128));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x130)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar2 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x128) = piVar2 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if (local_148[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x128));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x130)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar2 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x128) = piVar2 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if (local_148[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x128));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x130)) {
      lift_vector_push_back<int>(this_00,local_148);
    }
    else {
      *piVar2 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x128) = piVar2 + 1;
    }
  }
  local_148[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if (local_148[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x128));
    if (piVar2 != *(int **)(((unsigned char *)self) + 0x130)) {
      *piVar2 = local_148[0];
      *(int **)(((unsigned char *)self) + 0x128) = piVar2 + 1;
      iVar8 = 1;
      goto LAB_0046cd68;
    }
    lift_vector_push_back<int>(this_00,local_148);
  }
  iVar8 = 1;
LAB_0046cd68:
  do {
                    /* try { // try from 0046cd6c to 0046cd77 has its CatchHandler @ 0046cdfc */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    if (local_6f == '\x01') {
      piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x128));
      local_148[0] = iVar8;
      if (piVar2 < *(int **)(((unsigned char *)self) + 0x130)) {
        *piVar2 = iVar8;
        *(int **)(((unsigned char *)self) + 0x128) = piVar2 + 1;
      }
      else {
                    /* try { // try from 0046cd94 to 0046cd9f has its CatchHandler @ 0046cdf8 */
        lift_vector_push_back<int>(this_00,local_148);
      }
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 != 0x1a);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaState_CMenuCampCharaState(0x36c680UL, (void *)static_cast<void (*)(CMenuCampCharaState *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaState_CMenuCampCharaState));
