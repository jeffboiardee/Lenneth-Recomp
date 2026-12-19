#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaStateAbi @ 0x4955f0

/* CMenuCampCharaStateAbi_CMenuCampCharaStateAbi(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateAbi_CMenuCampCharaStateAbi(CMenuCampCharaStateAbi *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *this_00;
  void
  *this_01;
  int *piVar1;
  long *plVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined *puVar5;
  int iVar6;
  long lVar7;
  CSSBPManager *this_02;
  CMenuCampCharaStateAbi *pCVar8;
  StInfoSSAE *this_03;
  float fVar9;
  StInfoSSAE *local_158;
  long lStack_150;
  byte local_bc;
  char local_7f;
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  this_00 = (void *)(((unsigned char *)self) + 0x178);
  this_01 = (void
             *)(((unsigned char *)self) + 0x198);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc0a60) + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 0x160) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x164) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x168) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x16c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x188) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x198) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x34;
                    /* try { // try from 00495674 to 0049569f has its CatchHandler @ 00495ecc */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Abi");
  *(unsigned char *)((char *)((unsigned char *)self) + 0x140) = 0x0;
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004956a4 to 004956a7 has its CatchHandler @ 00495e94 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar5 = this_02;
  }
                    /* try { // try from 004956ac to 004956ef has its CatchHandler @ 00495ecc */
  iVar6 = CSSBPManager_CreateGroup(this_02);
  pCVar8 = (CMenuCampCharaStateAbi *)(((unsigned char *)self) + 0x60);
  *(int *)pCVar8 = iVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateAbiPosTblCommon_00bc25a0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004956fc to 004957b3 has its CatchHandler @ 00495ec0 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
  }
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
                    /* try { // try from 004957cc to 004957e3 has its CatchHandler @ 00495ecc */
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateAbiPosTblFigh_00bc5610, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0xb0)
             ,7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004957f0 to 004958a7 has its CatchHandler @ 00495ebc */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xc0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 200) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 200),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xe0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2788);
  }
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
                    /* try { // try from 004958c4 to 004958db has its CatchHandler @ 00495ecc */
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateAbiPosTblMagic_00bc42b8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0xe8),0xb,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xe8) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004958e8 to 00495a0f has its CatchHandler @ 00495ec8 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xf0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xf8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x100) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x100),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x100),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x108) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x110) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x118) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x120) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x128) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x130) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x138) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),*(int *)pCVar8);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),0x2788);
  }
  this_03 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x148) = this_03;
                    /* try { // try from 00495a18 to 00495b07 has its CatchHandler @ 00495ecc */
  fVar9 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_03,fVar9,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x148) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),1,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x150) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x150) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),2,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x158) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x158) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),0,false);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x8d8),-14.0,3.0);
  FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x928),1.0);
  FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x978),1.0);
  FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x9c8),1.0);
  *(undefined4 *)(((unsigned char *)self) + 0x170) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
                    /* try { // try from 00495b14 to 00495bf3 has its CatchHandler @ 00495eb4 */
  (*(uint32_t *)((char *)&local_158 + 0)) = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if ((int)local_158 != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x180));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x188)) {
      lift_vector_push_back<int>(this_00,(int *)&local_158);
    }
    else {
      *piVar1 = (int)local_158;
      *(int **)(((unsigned char *)self) + 0x180) = piVar1 + 1;
    }
  }
  (*(uint32_t *)((char *)&local_158 + 0)) = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if ((int)local_158 != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x180));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x188)) {
      lift_vector_push_back<int>(this_00,(int *)&local_158);
    }
    else {
      *piVar1 = (int)local_158;
      *(int **)(((unsigned char *)self) + 0x180) = piVar1 + 1;
    }
  }
  (*(uint32_t *)((char *)&local_158 + 0)) = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if ((int)local_158 != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x180));
    if (piVar1 == *(int **)(((unsigned char *)self) + 0x188)) {
      lift_vector_push_back<int>(this_00,(int *)&local_158);
    }
    else {
      *piVar1 = (int)local_158;
      *(int **)(((unsigned char *)self) + 0x180) = piVar1 + 1;
    }
  }
  (*(uint32_t *)((char *)&local_158 + 0)) = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if ((int)local_158 != 0) {
    piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x180));
    if (piVar1 != *(int **)(((unsigned char *)self) + 0x188)) {
      *piVar1 = (int)local_158;
      *(int **)(((unsigned char *)self) + 0x180) = piVar1 + 1;
      iVar6 = 1;
      goto LAB_00495c10;
    }
    lift_vector_push_back<int>(this_00,(int *)&local_158);
  }
  iVar6 = 1;
LAB_00495c10:
  do {
                    /* try { // try from 00495c14 to 00495c1f has its CatchHandler @ 00495ed0 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar6);
    if (local_7f == '\x01') {
      piVar1 = (int *)(*(int **)(((unsigned char *)self) + 0x180));
      (*(uint32_t *)((char *)&local_158 + 0)) = iVar6;
      if (piVar1 < *(int **)(((unsigned char *)self) + 0x188)) {
        *piVar1 = iVar6;
        *(int **)(((unsigned char *)self) + 0x180) = piVar1 + 1;
      }
      else {
                    /* try { // try from 00495c3c to 00495c47 has its CatchHandler @ 00495eb8 */
        lift_vector_push_back<int>(this_00,(int *)&local_158);
      }
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 != 0x1a);
                    /* try { // try from 00495c54 to 00495c5b has its CatchHandler @ 00495eac */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x170));
  lVar7 = 0xf0;
  ((unsigned char *)self)[400] = (unsigned char)((local_bc >> 1 ^ 0xff) & 1);
  do {
    local_158 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar7));
    *(undefined2 *)(((unsigned char *)local_158) + 5) = 0x101;
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x1e0));
    if (plVar2 == *(long **)(((unsigned char *)self) + 0x1e8)) {
                    /* try { // try from 00495cac to 00495cb7 has its CatchHandler @ 00495ec4 */
      lift_vector_push_back<CMenuCampCharaStateAbi::ABI_BUTTON>((void
                  *)(((unsigned char *)self) + 0x1d8),(ABI_BUTTON *)&local_158);
    }
    else {
      plVar2[1] = lStack_150;
      *plVar2 = (long)local_158;
      *(long **)(((unsigned char *)self) + 0x1e0) = plVar2 + 2;
    }
    lVar7 = lVar7 + 8;
  } while (lVar7 != 0x140);
  *(long *)(((unsigned char *)self) + 0x1f0) = *(long *)(((unsigned char *)self) + 0xe8);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xe8) + 5) = 0x101;
  local_158 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0));
  *(undefined2 *)(((unsigned char *)local_158) + 5) = 0x101;
                    /* try { // try from 00495cdc to 00495dab has its CatchHandler @ 00495eb0 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_158,1,false);
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1a0));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1a8)) {
    lift_vector_push_back<CMenuCampCharaStateAbi::ABI_BUTTON>(this_01,(ABI_BUTTON *)&local_158);
  }
  else {
    puVar3[1] = (undefined8)(lStack_150);
    *puVar3 = (undefined8)(local_158);
    *(undefined8 **)(((unsigned char *)self) + 0x1a0) = puVar3 + 2;
  }
  local_158 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8));
  *(undefined2 *)(((unsigned char *)local_158) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_158,1,false);
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1a0));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1a8)) {
    lift_vector_push_back<CMenuCampCharaStateAbi::ABI_BUTTON>(this_01,(ABI_BUTTON *)&local_158);
  }
  else {
    puVar3[1] = (undefined8)(lStack_150);
    *puVar3 = (undefined8)(local_158);
    *(undefined8 **)(((unsigned char *)self) + 0x1a0) = puVar3 + 2;
  }
  local_158 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0));
  *(undefined2 *)(((unsigned char *)local_158) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_158,1,false);
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1a0));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1a8)) {
    lift_vector_push_back<CMenuCampCharaStateAbi::ABI_BUTTON>(this_01,(ABI_BUTTON *)&local_158);
  }
  else {
    puVar3[1] = (undefined8)(lStack_150);
    *puVar3 = (undefined8)(local_158);
    *(undefined8 **)(((unsigned char *)self) + 0x1a0) = puVar3 + 2;
  }
  *(long *)(((unsigned char *)self) + 0x1b0) = *(long *)(((unsigned char *)self) + 0xd8);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd8) + 5) = 0x101;
                    /* try { // try from 00495dc0 to 00495e57 has its CatchHandler @ 00495ecc */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b0),1,false);
  *(long *)(((unsigned char *)self) + 0x1b8) = *(long *)(((unsigned char *)self) + 200);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 200) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b8),1,false);
  *(long *)(((unsigned char *)self) + 0x1c0) = *(long *)(((unsigned char *)self) + 0xe0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xe0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c0),1,false);
  *(long *)(((unsigned char *)self) + 0x1c8) = *(long *)(((unsigned char *)self) + 0xd0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x170) + -1,false)
  ;
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x277b);
  CMenuCampCharaStateAbi_UpDateScreen(self);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateAbi_CMenuCampCharaStateAbi(0x3955f0UL, (void *)static_cast<void (*)(CMenuCampCharaStateAbi *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateAbi_CMenuCampCharaStateAbi));
