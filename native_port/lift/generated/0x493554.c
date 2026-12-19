#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampCharaStateEqu @ 0x493554

/* CMenuCampCharaStateEqu_CMenuCampCharaStateEqu(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateEqu_CMenuCampCharaStateEqu(CMenuCampCharaStateEqu *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *this_00;
  ulong uVar1;
  int *piVar2;
  long lVar3;
  undefined *puVar4;
  undefined4 uVar5;
  ScrollModule *this_01;
  Node *pNVar6;
  void *pvVar7;
  undefined8 *puVar8;
  long lVar9;
  ulong uVar10;
  int iVar11;
  CSSBPManager *this_02;
  StInfoSSAE *pSVar12;
  ulong uVar13;
  CSprSSBP *this_03;
  void *__src;
  size_t __n;
  int iVar14;
  float fVar15;
  int local_160;
  undefined4 uStack_15c;
  undefined4 local_158;
  char local_87;
  long local_70;
  
  lVar3 = tpidr_el0;
  local_70 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc2638, 0, 8);
  this_00 = (void *)(((unsigned char *)self) + 0x138);
  *(undefined4 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined **)self = puVar4 + 0x10;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x124) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x128) = 0;
  ((unsigned char *)self)[300] = (unsigned char)0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x198) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x37;
                    /* try { // try from 004935d4 to 004935f7 has its CatchHandler @ 00493d94 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Equ");
  *(undefined4 *)(((unsigned char *)self) + 0x130) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
  this_01 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 004935fc to 0049362b has its CatchHandler @ 00493d74 */
  ScrollModule_ScrollModule(this_01,350.0,445.0,0x2788,600.0,490.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x188) = this_01;
                    /* try { // try from 00493630 to 00493657 has its CatchHandler @ 00493d94 */
  ScrollModule_addScrollBar(this_01,0x2788,16.0);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049365c to 0049365f has its CatchHandler @ 00493d70 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar4 = this_02;
  }
                    /* try { // try from 00493664 to 004936a7 has its CatchHandler @ 00493d94 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateEquPosTbl_00bc1fd8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),9,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004936b0 to 004937a3 has its CatchHandler @ 00493d90 */
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
  }
                    /* try { // try from 004937a8 to 004937e3 has its CatchHandler @ 00493d94 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2779);
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateEquPosTbl_scroll_00bc4280, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0xc0),10,*(void **)(((unsigned char *)self) + 0x188),(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xc0) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004937f0 to 00493883 has its CatchHandler @ 00493d88 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 200) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 200),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xd8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xe0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xe8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xe8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xf0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xf0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xf8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xf8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x100) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x100),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x108) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar12 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x150) = 0x0;
  *(StInfoSSAE **)(((unsigned char *)self) + 0x158) = pSVar12;
                    /* try { // try from 00493890 to 004939d7 has its CatchHandler @ 00493d94 */
  fVar15 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar12,fVar15,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x158) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),0x2788);
  *(long *)(((unsigned char *)self) + 0x160) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),0x2788);
  *(long *)(((unsigned char *)self) + 0x168) = *(long *)(((unsigned char *)self) + 0xa0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x110) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x110) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),2,false);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x118) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x118) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),0,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa8) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa8),(char *)0x1b,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes6_00bc5750, 0, 8));
                    /* try { // try from 004939dc to 00493abb has its CatchHandler @ 00493d84 */
  local_160 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if (local_160 != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x140));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x148)) {
      lift_vector_push_back<int>(this_00,&local_160);
    }
    else {
      *piVar2 = local_160;
      *(int **)(((unsigned char *)self) + 0x140) = piVar2 + 1;
    }
  }
  local_160 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if (local_160 != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x140));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x148)) {
      lift_vector_push_back<int>(this_00,&local_160);
    }
    else {
      *piVar2 = local_160;
      *(int **)(((unsigned char *)self) + 0x140) = piVar2 + 1;
    }
  }
  local_160 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if (local_160 != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x140));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0x148)) {
      lift_vector_push_back<int>(this_00,&local_160);
    }
    else {
      *piVar2 = local_160;
      *(int **)(((unsigned char *)self) + 0x140) = piVar2 + 1;
    }
  }
  local_160 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if (local_160 != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x140));
    if (piVar2 != *(int **)(((unsigned char *)self) + 0x148)) {
      *piVar2 = local_160;
      *(int **)(((unsigned char *)self) + 0x140) = piVar2 + 1;
      iVar11 = 1;
      goto LAB_00493ad8;
    }
    lift_vector_push_back<int>(this_00,&local_160);
  }
  iVar11 = 1;
LAB_00493ad8:
  do {
                    /* try { // try from 00493adc to 00493ae7 has its CatchHandler @ 00493d98 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
    if (local_87 == '\x01') {
      piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0x140));
      local_160 = iVar11;
      if (piVar2 < *(int **)(((unsigned char *)self) + 0x148)) {
        *piVar2 = iVar11;
        *(int **)(((unsigned char *)self) + 0x140) = piVar2 + 1;
      }
      else {
                    /* try { // try from 00493b04 to 00493b0f has its CatchHandler @ 00493d8c */
        lift_vector_push_back<int>(this_00,&local_160);
      }
    }
    iVar11 = iVar11 + 1;
  } while (iVar11 != 0x1a);
  iVar14 = 0;
  iVar11 = 0x120;
  do {
    this_03 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00493b68 to 00493c5b has its CatchHandler @ 00493d9c */
    pNVar6 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x188));
    pSVar12 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_03,"camp_btn_equ_list01",0x2788,pNVar6);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar12,"02_tap",0);
    CSprSSBP_StInfoSSAE_SetPos(pSVar12,356.0,(float)iVar11);
    CSprSSBP_StInfoSSAE_BindTouch(pSVar12,-0x118,-0x26,0x118,0x26);
    *(undefined2 *)(((unsigned char *)pSVar12) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetGroup(pSVar12,*(int *)(((unsigned char *)self) + 0x60));
    ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x188),pSVar12);
    puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x178));
    if (puVar8 == *(undefined8 **)(((unsigned char *)self) + 0x180)) {
      __src = *(void **)(((unsigned char *)self) + 0x170);
      __n = (long)puVar8 - (long)__src;
      uVar1 = ((long)__n >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar1) {
                    /* try { // try from 00493d60 to 00493d67 has its CatchHandler @ 00493d6c */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar9 = (long)*(undefined8 **)(((unsigned char *)self) + 0x180) - (long)__src >> 3;
      uVar13 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar9 * -0x5555555555555555) < 0x555555555555555) {
        uVar10 = lVar9 * 0x5555555555555556;
        uVar13 = uVar1;
        if (uVar1 <= uVar10) {
          uVar13 = uVar10;
        }
        if (uVar13 != 0) goto LAB_00493c50;
        pvVar7 = (void *)0x0;
      }
      else {
LAB_00493c50:
        pvVar7 = (decltype(pvVar7))lift_new(uVar13 * 0x18);
      }
      puVar8 = (undefined8 *)((long)pvVar7 + ((long)__n >> 3) * 8);
      *puVar8 = (undefined8)(pSVar12);
      *(int *)(puVar8 + 1) = iVar14;
      *(undefined4 *)((long)puVar8 + 0x14) = local_158;
      *(ulong *)((long)puVar8 + 0xc) = CONCAT44(uStack_15c,local_160);
      if (0 < (long)__n) {
        memcpy((void *)((long)puVar8 - __n),__src,__n);
      }
      *(void **)(((unsigned char *)self) + 0x170) = (void *)((long)puVar8 - __n);
      *(undefined8 **)(((unsigned char *)self) + 0x178) = puVar8 + 3;
      *(void **)(((unsigned char *)self) + 0x180) = (void *)((long)pvVar7 + uVar13 * 0x18);
      if (__src != (void *)0x0) {
        lift_delete(__src);
      }
    }
    else {
      *puVar8 = (undefined8)(pSVar12);
      *(int *)(puVar8 + 1) = iVar14;
      *(undefined4 *)((long)puVar8 + 0x14) = local_158;
      *(ulong *)((long)puVar8 + 0xc) = CONCAT44(uStack_15c,local_160);
      *(undefined8 **)(((unsigned char *)self) + 0x178) = puVar8 + 3;
    }
    iVar11 = iVar11 + 0x7b;
    iVar14 = iVar14 + 1;
    if (iVar11 == 0x5ee) {
                    /* try { // try from 00493cc8 to 00493d17 has its CatchHandler @ 00493d94 */
      ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 0x188),0x10);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x130) + -1,false);
      CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),false);
      CMenuCampCharaStateEqu_UpdateString(self);
      if (*(float *)(((unsigned char *)param_1) + 0x1bc) != 0.0) {
        ScrollModule_attachPos(*(ScrollModule **)(((unsigned char *)self) + 0x188),*(float *)(((unsigned char *)param_1) + 0x1bc));
      }
      *(undefined4 *)(((unsigned char *)param_1) + 0x1bc) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 400) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar3 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampCharaStateEqu_CMenuCampCharaStateEqu(0x393554UL, (void *)static_cast<void (*)(CMenuCampCharaStateEqu *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateEqu_CMenuCampCharaStateEqu));
