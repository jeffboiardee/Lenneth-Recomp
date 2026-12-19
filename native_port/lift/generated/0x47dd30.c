#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_00480e2c(...);
// CMenuCampCharaStateExp @ 0x47dd30

/* CMenuCampCharaStateExp_CMenuCampCharaStateExp(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateExp_CMenuCampCharaStateExp(CMenuCampCharaStateExp *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *this_00;
  void
  *this_01;
  void *pvVar1;
  int *piVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined *puVar5;
  undefined4 uVar6;
  StInfoSSAE *pSVar7;
  undefined8 uVar8;
  int iVar9;
  undefined8 uVar10;
  CSSBPManager *this_02;
  long lVar11;
  float fVar12;
    alignas(8) unsigned char frame_180[0x18];
    alignas(8) unsigned char frame_168[0x18];
  char local_8f;
  char acStack_78 [16];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  this_00 = (void *)(((unsigned char *)self) + 0x168);
  this_01 = (void
             *)(((unsigned char *)self) + 0x1c0);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1018) + 0x10;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x158) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x15c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x160) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x1a8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1ac) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x1b0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1b4) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x180) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x39;
                    /* try { // try from 0047ddc4 to 0047ddeb has its CatchHandler @ 0047e704 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Exp");
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0047ddf0 to 0047ddf3 has its CatchHandler @ 0047e688 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar5 = this_02;
  }
                    /* try { // try from 0047ddf8 to 0047de33 has its CatchHandler @ 0047e704 */
  uVar6 = (decltype(uVar6))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateExpPosTbl_00bc5b10, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0047de40 to 0047def7 has its CatchHandler @ 0047e700 */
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
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
                    /* try { // try from 0047df10 to 0047df27 has its CatchHandler @ 0047e704 */
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateExpPosTbl_tab_00bc37c0, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0xb0)
             ,7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0047df34 to 0047dfeb has its CatchHandler @ 0047e6fc */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xc0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 200) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 200),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xe0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2788);
  }
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
                    /* try { // try from 0047e00c to 0047e023 has its CatchHandler @ 0047e704 */
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateExpPosTbl_key_00bc0ea0, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0xe8)
             ,0xd,(void *)0x0,(StAutoBindOption *)0x0);
  lVar11 = 0xe8;
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8));
  while( true ) {
    if (pSVar7 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0047e048 to 0047e057 has its CatchHandler @ 0047e70c */
      CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + lVar11),0x2788);
    }
    lVar11 = lVar11 + 8;
    if (lVar11 == 0x150) break;
    pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar11));
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x188) = pSVar7;
                    /* try { // try from 0047e064 to 0047e113 has its CatchHandler @ 0047e704 */
  fVar12 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar7,fVar12,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x188) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x188),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x188),0x2788);
  iVar9 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  uVar10 = *(undefined8 *)(((unsigned char *)self) + 0x98);
  *(int *)(((unsigned char *)self) + 0x164) = iVar9;
  uVar8 = (decltype(uVar8))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar9);
  CSprSSBP_StInfoSSAE_SetString((int)uVar10,(char *)0x0,uVar8);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x164) + -1,false)
  ;
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2779);
  uVar8 = *(undefined8 *)(((unsigned char *)self) + 0x98);
                    /* try { // try from 0047e120 to 0047e143 has its CatchHandler @ 0047e6ec */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x164));
  FUN_00480e2c(acStack_78);
  lift_string_lift_string(((lift_string *)frame_180),acStack_78);
  pvVar1 = (void *)((ulong)((lift_string *)frame_180) | 1);
  if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_180 + 0x10)));
  }
                    /* try { // try from 0047e158 to 0047e163 has its CatchHandler @ 0047e6a8 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar8,(char *)0x1,pvVar1);
  if (((byte)((unsigned char *)frame_180)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_180 + 0x10))));
  }
                    /* try { // try from 0047e17c to 0047e183 has its CatchHandler @ 0047e704 */
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x928),8.0);
  uVar8 = *(undefined8 *)(((unsigned char *)self) + 0x98);
                    /* try { // try from 0047e18c to 0047e1ab has its CatchHandler @ 0047e6e8 */
  CampDataBaseManager_getExpJewel(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  FUN_00480e2c(acStack_78);
  lift_string_lift_string
            ((lift_string *)
             ((StInfoSSAE **)((char *)frame_168 + 0x0)),acStack_78);
  pvVar1 = (void *)((ulong)((StInfoSSAE **)((char *)frame_168 + 0x0)) | 1);
  if (((ulong)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_168 + 0x10)));
  }
                    /* try { // try from 0047e1c0 to 0047e1cb has its CatchHandler @ 0047e694 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar8,(char *)0x2,pvVar1);
  if (((ulong)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_168 + 0x10))));
  }
                    /* try { // try from 0047e1e4 to 0047e263 has its CatchHandler @ 0047e704 */
  FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x98) + 0x978),8.0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x198) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x198) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x198),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x198),2,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1a0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1a0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a0),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a0),0,false);
                    /* try { // try from 0047e268 to 0047e347 has its CatchHandler @ 0047e6f0 */
  (*((StInfoSSAE **)((char *)frame_168 + 0x0)))._0_4_ = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if ((int)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x170));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x178)) {
      lift_vector_push_back<int>(this_00,(int *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
    }
    else {
      *piVar2 = (int)(*((StInfoSSAE **)((char *)frame_168 + 0x0)));
      *(int **)(((unsigned char *)self) + 0x170) = piVar2 + 1;
    }
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0)))._0_4_ = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if ((int)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x170));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x178)) {
      lift_vector_push_back<int>(this_00,(int *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
    }
    else {
      *piVar2 = (int)(*((StInfoSSAE **)((char *)frame_168 + 0x0)));
      *(int **)(((unsigned char *)self) + 0x170) = piVar2 + 1;
    }
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0)))._0_4_ = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if ((int)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x170));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x178)) {
      lift_vector_push_back<int>(this_00,(int *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
    }
    else {
      *piVar2 = (int)(*((StInfoSSAE **)((char *)frame_168 + 0x0)));
      *(int **)(((unsigned char *)self) + 0x170) = piVar2 + 1;
    }
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0)))._0_4_ = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if ((int)(*((StInfoSSAE **)((char *)frame_168 + 0x0))) != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x170));
    if (piVar2 != *(int **)(((unsigned char *)self) + 0x178)) {
      *piVar2 = (int)(*((StInfoSSAE **)((char *)frame_168 + 0x0)));
      *(int **)(((unsigned char *)self) + 0x170) = piVar2 + 1;
      iVar9 = 1;
      goto LAB_0047e364;
    }
    lift_vector_push_back<int>(this_00,(int *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  iVar9 = 1;
LAB_0047e364:
  do {
                    /* try { // try from 0047e368 to 0047e373 has its CatchHandler @ 0047e708 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar9);
    if (local_8f == '\x01') {
      piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x170));
      (*((StInfoSSAE **)((char *)frame_168 + 0x0)))._0_4_ = iVar9;
      if (piVar2 < *(int **)(((unsigned char *)self) + 0x178)) {
        *piVar2 = iVar9;
        *(int **)(((unsigned char *)self) + 0x170) = piVar2 + 1;
      }
      else {
                    /* try { // try from 0047e390 to 0047e39b has its CatchHandler @ 0047e6f4 */
        lift_vector_push_back<int>(this_00,(int *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
      }
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 != 0x1a);
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 0xb8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x180) = 0x0;
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
                    /* try { // try from 0047e3b8 to 0047e597 has its CatchHandler @ 0047e6f8 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 0;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)((ulong)(*((uint *)((char *)frame_168 + 0x8))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 0xc0);
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 1;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)(CONCAT44(1,(*((uint *)((char *)frame_168 + 0x8)))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 200);
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 2;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)(CONCAT44(2,(*((uint *)((char *)frame_168 + 0x8)))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 0xd0);
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 3;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)(CONCAT44(3,(*((uint *)((char *)frame_168 + 0x8)))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 0xd8);
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 4;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)(CONCAT44(4,(*((uint *)((char *)frame_168 + 0x8)))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + 0xe0);
  *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
  (*((undefined4 *)((char *)frame_168 + 0xc))) = 5;
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1c8));
  if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x1d0)) {
    lift_vector_push_back<CMenuCampCharaStateExp::ADD_EXP_BUTTON>(this_01,(ADD_EXP_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
  }
  else {
    puVar3[1] = (undefined8)(CONCAT44(5,(*((uint *)((char *)frame_168 + 0x8)))));
    *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
    *(undefined8 **)(((unsigned char *)self) + 0x1c8) = puVar3 + 2;
  }
  *(long *)(((unsigned char *)self) + 0x1e0) = *(long *)(((unsigned char *)self) + 0x148);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x148) + 5) = 0x101;
                    /* try { // try from 0047e5ac to 0047e5bb has its CatchHandler @ 0047e704 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1e0),1,false);
  lVar11 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e8) = *(undefined8 *)(((unsigned char *)self) + 0xf0);
  do {
    (*((StInfoSSAE **)((char *)frame_168 + 0x0))) = *(StInfoSSAE **)(((unsigned char *)self) + lVar11 * 8 + 0xf8);
    *(undefined2 *)(((unsigned char *)(*((StInfoSSAE **)((char *)frame_168 + 0x0)))) + 5) = 0x101;
                    /* try { // try from 0047e5fc to 0047e627 has its CatchHandler @ 0047e710 */
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime((*((StInfoSSAE **)((char *)frame_168 + 0x0))),1,false);
    (*((undefined4 *)((char *)frame_168 + 0xc))) = (undefined4)lVar11;
    (*((uint *)((char *)frame_168 + 0x8))) = CONCAT31((*((uint *)((char *)frame_168 + 0x8)))._1_3_,1);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1f8));
    if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x200)) {
      lift_vector_push_back<CMenuCampCharaStateExp::NUMBER_BUTTON>((void
                  *)(((unsigned char *)self) + 0x1f0),(NUMBER_BUTTON *)((StInfoSSAE **)((char *)frame_168 + 0x0)));
    }
    else {
      puVar3[1] = (undefined8)(CONCAT44((*((undefined4 *)((char *)frame_168 + 0xc))),(*((uint *)((char *)frame_168 + 0x8)))));
      *puVar3 = (undefined8)((*((StInfoSSAE **)((char *)frame_168 + 0x0))));
      *(undefined8 **)(((unsigned char *)self) + 0x1f8) = puVar3 + 2;
    }
    lVar11 = lVar11 + 1;
  } while (lVar11 != 10);
                    /* try { // try from 0047e62c to 0047e63b has its CatchHandler @ 0047e704 */
  CMenuCampCharaStateExp_UpdateScreen(self);
  CMenuCampCharaStateExp_UpdateScreenByModeChange(self);
  *(undefined8 *)(((unsigned char *)self) + 0x1b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x15c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x159) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateExp_CMenuCampCharaStateExp(0x37dd30UL, (void *)static_cast<void (*)(CMenuCampCharaStateExp *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateExp_CMenuCampCharaStateExp));
