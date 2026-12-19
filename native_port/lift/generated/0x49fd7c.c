#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_004a23c4(...);
// CMenuCampItemAtomic @ 0x49fd7c

/* CMenuCampItemAtomic_CMenuCampItemAtomic(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemAtomic_CMenuCampItemAtomic(CMenuCampItemAtomic *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  long lVar2;
  undefined4 uVar3;
  ScrollModule *this_00;
  void *pvVar4;
  Node *pNVar5;
  LoopScrollAttachment *this_01;
  int iVar6;
  ulong uVar7;
  long lVar8;
  ulong uVar9;
  CSSBPManager *this_02;
  StInfoSSAE *pSVar10;
  undefined8 uVar11;
  void *pvVar12;
  CSprSSBP *this_03;
  size_t sVar13;
  uint uVar14;
  int iVar15;
  ulong uVar16;
  undefined8 *puVar17;
  float fVar18;
  lift_vreg auVar19;
    alignas(8) unsigned char frame_90[0x18];
  char acStack_78 [16];
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc09f8) + 0x10;
  ((unsigned char *)self)[200] = (unsigned char)0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xd8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe8) = 0x0;
  *(undefined **)self = puVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x14c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x144) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x15c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x154) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x16c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x164) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x174) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x184) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x19c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x194) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1a4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2a;
                    /* try { // try from 0049fe20 to 0049fe37 has its CatchHandler @ 004a0608 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Atomic");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 0049fe3c to 0049fe6b has its CatchHandler @ 004a05e4 */
  ScrollModule_ScrollModule(this_00,340.0,428.0,0x271a,600.0,525.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xf0) = this_00;
                    /* try { // try from 0049fe70 to 0049fe97 has its CatchHandler @ 004a0608 */
  ScrollModule_addScrollBar(this_00,0x271a,16.0);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049fe9c to 0049fe9f has its CatchHandler @ 004a05cc */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar1 = this_02;
  }
                    /* try { // try from 0049fea4 to 0049fee3 has its CatchHandler @ 004a0608 */
  uVar3 = (decltype(uVar3))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemAtomicPosTbl_00bc4520, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),9,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 0049fef0 to 0049ffdf has its CatchHandler @ 004a0604 */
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
  pSVar10 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1b0) = pSVar10;
                    /* try { // try from 0049ffe8 to 004a00b3 has its CatchHandler @ 004a0608 */
  fVar18 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar10,fVar18,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1b0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b0),0x2788);
  *(long *)(((unsigned char *)self) + 0x1b8) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b8),0x2788);
  *(long *)(((unsigned char *)self) + 0x1c0) = *(long *)(((unsigned char *)self) + 0x90);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c0),0x2788);
  *(long *)(((unsigned char *)self) + 0x1c8) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),0x2788);
  uVar3 = (decltype(uVar3))CampDataBaseManager_getCSMode();
  uVar11 = *(undefined8 *)(((unsigned char *)self) + 0xb0);
  *(undefined4 *)(((unsigned char *)self) + 0x1e8) = uVar3;
                    /* try { // try from 004a00c0 to 004a00eb has its CatchHandler @ 004a05fc */
  auVar19 = CampDataBaseManager_getMatPower(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  FUN_004a23c4(acStack_78,LIFT_LANE(auVar19, 8, 8),"%u",LIFT_LANE(auVar19, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)((char *)frame_90 + 0x0)),acStack_78);
  pvVar12 = (void *)((ulong)((lift_string *)((char *)frame_90 + 0x0)) | 1);
  if (((byte)((unsigned char *)frame_90)[0x0] & 1) != 0) {
    pvVar12 = (*((void **)((char *)frame_90 + 0x10)));
  }
                    /* try { // try from 004a0100 to 004a010b has its CatchHandler @ 004a05d0 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar11,(char *)0x0,pvVar12);
  if (((byte)((unsigned char *)frame_90)[0x0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_ItemAtmMes_00bc2878, 0, 8);
                    /* try { // try from 004a0138 to 004a0207 has its CatchHandler @ 004a0608 */
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x1,
             *(undefined8 *)((*(unsigned char **)&PTR_ItemAtmMes_00bc2878) + (long)*(int *)(((unsigned char *)self) + 0x1e8) * 0x18));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x2,
             *(undefined8 *)(puVar1 + (long)*(int *)(((unsigned char *)self) + 0x1e8) * 0x18 + 8));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x3,
             *(undefined8 *)(puVar1 + (long)*(int *)(((unsigned char *)self) + 0x1e8) * 0x18 + 0x10));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x8,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes2_00bc24c8, 0, 8));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1d0) = *(StInfoSSAE **)(((unsigned char *)self) + 0xa0);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),3,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d0),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1d8) = *(StInfoSSAE **)(((unsigned char *)self) + 0xa8);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),2,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d8),0x2788);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x1d8),(char *)0x0,"---");
  CampDataBaseManager_getUseEquArtyItemDataItemCodeSet(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(void *)(((unsigned char *)self) + 0x148),
             (void *)(((unsigned char *)self) + 0x160),(void *)(((unsigned char *)self) + 0x178));
  uVar7 = *(long *)(((unsigned char *)self) + 0x150) - *(long *)(((unsigned char *)self) + 0x148) >> 2;
  *(int *)(((unsigned char *)self) + 0x140) = (int)uVar7;
  if ((uVar7 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x168) - *(long *)(((unsigned char *)self) + 0x160) >> 2)) {
    uVar7 = (ulong)(*(long *)(((unsigned char *)self) + 0x168) - *(long *)(((unsigned char *)self) + 0x160)) >> 2;
    *(int *)(((unsigned char *)self) + 0x140) = (int)uVar7;
  }
  iVar6 = (int)uVar7;
  if ((uVar7 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x180) - *(long *)(((unsigned char *)self) + 0x178) >> 2)) {
    iVar6 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x180) - *(long *)(((unsigned char *)self) + 0x178)) >> 2);
    *(int *)(((unsigned char *)self) + 0x140) = iVar6;
  }
  if (iVar6 != 0) {
    uVar14 = 0;
    do {
      puVar17 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x110));
      if (puVar17 == *(undefined8 **)(((unsigned char *)self) + 0x118)) {
        pvVar12 = *(void **)(((unsigned char *)self) + 0x108);
        sVar13 = (long)puVar17 - (long)pvVar12;
        uVar7 = ((long)sVar13 >> 2) * -0x5555555555555555 + 1;
        if (0x1555555555555555 < uVar7) {
                    /* try { // try from 004a05b8 to 004a05bf has its CatchHandler @ 004a05c4 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar8 = (long)*(undefined8 **)(((unsigned char *)self) + 0x118) - (long)pvVar12 >> 2;
        uVar16 = 0x1555555555555555;
        if ((ulong)(lVar8 * -0x5555555555555555) < 0xaaaaaaaaaaaaaaa) {
          uVar9 = lVar8 * 0x5555555555555556;
          uVar16 = uVar7;
          if (uVar7 <= uVar9) {
            uVar16 = uVar9;
          }
          if (uVar16 != 0) goto LAB_004a02ec;
          pvVar4 = (void *)0x0;
        }
        else {
LAB_004a02ec:
                    /* try { // try from 004a02f4 to 004a02f7 has its CatchHandler @ 004a0600 */
          pvVar4 = (decltype(pvVar4))lift_new(uVar16 * 0xc);
        }
        puVar17 = (undefined8 *)((long)pvVar4 + ((long)sVar13 >> 2) * 4);
        *puVar17 = (undefined8)(0xffffffffffffffff);
        if (0 < (long)sVar13) {
          memcpy((void *)((long)puVar17 - sVar13),pvVar12,sVar13);
        }
        *(void **)(((unsigned char *)self) + 0x108) = (void *)((long)puVar17 - sVar13);
        *(long *)(((unsigned char *)self) + 0x110) = (long)puVar17 + 0xc;
        *(void **)(((unsigned char *)self) + 0x118) = (void *)((long)pvVar4 + uVar16 * 0xc);
        if (pvVar12 != (void *)0x0) {
          lift_delete(pvVar12);
        }
      }
      else {
        *puVar17 = (undefined8)(0xffffffffffffffff);
        *(long *)(((unsigned char *)self) + 0x110) = (long)puVar17 + 0xc;
      }
      uVar14 = uVar14 + 1;
    } while (uVar14 < *(uint *)(((unsigned char *)self) + 0x140));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x138) = 0;
                    /* try { // try from 004a034c to 004a0363 has its CatchHandler @ 004a0608 */
  ScrollModule_createLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xf0),1,7,120.0,16.0);
  iVar15 = 0;
  iVar6 = 0xe8;
  do {
    this_03 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 004a03b0 to 004a04df has its CatchHandler @ 004a0618 */
    pNVar5 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
    pSVar10 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_03,"camp_btn_item_list",0x2788,pNVar5);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"03_sel",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"04_none",0);
    CSprSSBP_StInfoSSAE_SetGroup(pSVar10,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPos(pSVar10,331.0,(float)iVar6);
    CSprSSBP_StInfoSSAE_BindTouch(pSVar10,-0x125,-0x37,0x125,0x37);
    this_01 = (LoopScrollAttachment *)
              ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xf0));
    LoopScrollAttachment_addButton(this_01,pSVar10,iVar15);
    puVar17 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x128));
    if (puVar17 == *(undefined8 **)(((unsigned char *)self) + 0x130)) {
      pvVar12 = *(void **)(((unsigned char *)self) + 0x120);
      sVar13 = (long)puVar17 - (long)pvVar12;
      uVar7 = ((long)sVar13 >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar7) {
                    /* try { // try from 004a05b0 to 004a05b7 has its CatchHandler @ 004a05c8 */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar8 = (long)*(undefined8 **)(((unsigned char *)self) + 0x130) - (long)pvVar12 >> 3;
      uVar16 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar8 * -0x5555555555555555) < 0x555555555555555) {
        uVar9 = lVar8 * 0x5555555555555556;
        uVar16 = uVar7;
        if (uVar7 <= uVar9) {
          uVar16 = uVar9;
        }
        if (uVar16 != 0) goto LAB_004a04d4;
        pvVar4 = (void *)0x0;
      }
      else {
LAB_004a04d4:
        pvVar4 = (decltype(pvVar4))lift_new(uVar16 * 0x18);
      }
      puVar17 = (undefined8 *)((long)pvVar4 + ((long)sVar13 >> 3) * 8);
      *puVar17 = (undefined8)(pSVar10);
      puVar17[2] = (undefined8)((*((undefined8 *)((char *)frame_90 + 0x8))));
      puVar17[1] = (undefined8)(lift_load(((lift_string *)((char *)frame_90 + 0x0)), 0, 8));
      if (0 < (long)sVar13) {
        memcpy((void *)((long)puVar17 - sVar13),pvVar12,sVar13);
      }
      *(void **)(((unsigned char *)self) + 0x120) = (void *)((long)puVar17 - sVar13);
      *(undefined8 **)(((unsigned char *)self) + 0x128) = puVar17 + 3;
      *(void **)(((unsigned char *)self) + 0x130) = (void *)((long)pvVar4 + uVar16 * 0x18);
      if (pvVar12 != (void *)0x0) {
        lift_delete(pvVar12);
      }
    }
    else {
      *puVar17 = (undefined8)(pSVar10);
      puVar17[2] = (undefined8)((*((undefined8 *)((char *)frame_90 + 0x8))));
      puVar17[1] = (undefined8)(lift_load(((lift_string *)((char *)frame_90 + 0x0)), 0, 8));
      *(undefined8 **)(((unsigned char *)self) + 0x128) = puVar17 + 3;
    }
    iVar6 = iVar6 + 0x78;
    iVar15 = iVar15 + 1;
    if (iVar6 == 0x430) {
      *(undefined4 *)(((unsigned char *)self) + 0x1a8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x1e0) = 0xffffffffffffffff;
                    /* try { // try from 004a0548 to 004a055b has its CatchHandler @ 004a0608 */
      CMenuCampItemAtomic_ChangeScreen(self,1,0);
      *(undefined4 *)(((unsigned char *)self) + 0x100) = 0xffffffff;
      *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x104) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampItemAtomic_CMenuCampItemAtomic(0x39fd7cUL, (void *)static_cast<void (*)(CMenuCampItemAtomic *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemAtomic_CMenuCampItemAtomic));
