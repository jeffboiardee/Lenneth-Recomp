#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampItemUse @ 0x497480

/* CMenuCampItemUse_CMenuCampItemUse(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemUse_CMenuCampItemUse(CMenuCampItemUse *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  long lVar2;
  undefined4 uVar3;
  int iVar4;
  ScrollModule *this_00;
  void *pvVar5;
  Node *pNVar6;
  LoopScrollAttachment *pLVar7;
  undefined8 uVar8;
  long lVar9;
  ulong uVar10;
  long lVar11;
  ulong uVar12;
  CSSBPManager *this_01;
  StInfoSSAE *pSVar13;
  void *pvVar14;
  CSprSSBP *this_02;
  size_t sVar15;
  uint uVar16;
  int iVar17;
  ulong uVar18;
  int iVar19;
  undefined8 *puVar20;
  float fVar21;
  undefined8 local_78;
  undefined8 uStack_70;
  
  lVar2 = tpidr_el0;
  lVar9 = *(long *)(lVar2 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc10f8) + 0x10;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x0;
  ((unsigned char *)self)[200] = (unsigned char)0x0;
  *(undefined **)self = puVar1;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1bc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x26;
                    /* try { // try from 00497524 to 0049753b has its CatchHandler @ 00497bf8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Use");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00497540 to 00497573 has its CatchHandler @ 00497bd0 */
  ScrollModule_ScrollModule(this_00,640.0,426.0,0x271a,1218.0,527.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xd0) = this_00;
                    /* try { // try from 00497578 to 0049759f has its CatchHandler @ 00497bf8 */
  ScrollModule_addScrollBar(this_00,0x271a,6.0);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004975a4 to 004975a7 has its CatchHandler @ 00497bcc */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar1 = this_01;
  }
                    /* try { // try from 004975ac to 004975e7 has its CatchHandler @ 00497bf8 */
  uVar3 = (decltype(uVar3))CSSBPManager_CreateGroup(this_01);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemUsePosTbl_00bc2b28, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 004975f4 to 004976ab has its CatchHandler @ 00497bf4 */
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
  pSVar13 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 400) = pSVar13;
                    /* try { // try from 004976b4 to 004977a3 has its CatchHandler @ 00497bf8 */
  fVar21 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar13,fVar21,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 400) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 400),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 400),0x2788);
  *(long *)(((unsigned char *)self) + 0x198) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x198),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x198),0x2788);
  *(long *)(((unsigned char *)self) + 0x1a0) = *(long *)(((unsigned char *)self) + 0x90);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a0),0x2788);
  *(long *)(((unsigned char *)self) + 0x1a8) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a8),0x2788);
  uVar8 = *(undefined8 *)lift_load(&PTR_CampLongTapMes2_00bc24c8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0;
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x8,uVar8);
  CampDataBaseManager_getUseEquArtyItemDataItemCodeSet(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(void *)(((unsigned char *)self) + 0x128),
             (void *)(((unsigned char *)self) + 0x140),(void *)(((unsigned char *)self) + 0x158));
  uVar10 = *(long *)(((unsigned char *)self) + 0x130) - *(long *)(((unsigned char *)self) + 0x128) >> 2;
  *(int *)(((unsigned char *)self) + 0x124) = (int)uVar10;
  if ((uVar10 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x148) - *(long *)(((unsigned char *)self) + 0x140) >> 2)) {
    uVar10 = (ulong)(*(long *)(((unsigned char *)self) + 0x148) - *(long *)(((unsigned char *)self) + 0x140)) >> 2;
    *(int *)(((unsigned char *)self) + 0x124) = (int)uVar10;
  }
  iVar4 = (int)uVar10;
  if ((uVar10 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x160) - *(long *)(((unsigned char *)self) + 0x158) >> 2)) {
    iVar4 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x160) - *(long *)(((unsigned char *)self) + 0x158)) >> 2);
    *(int *)(((unsigned char *)self) + 0x124) = iVar4;
  }
  if (iVar4 != 0) {
    uVar16 = 0;
    do {
      puVar20 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf0));
      if (puVar20 == *(undefined8 **)(((unsigned char *)self) + 0xf8)) {
        pvVar14 = *(void **)(((unsigned char *)self) + 0xe8);
        sVar15 = (long)puVar20 - (long)pvVar14;
        uVar10 = ((long)sVar15 >> 2) * -0x5555555555555555 + 1;
        if (0x1555555555555555 < uVar10) {
                    /* try { // try from 00497bb8 to 00497bbf has its CatchHandler @ 00497bc4 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar11 = (long)*(undefined8 **)(((unsigned char *)self) + 0xf8) - (long)pvVar14 >> 2;
        uVar18 = 0x1555555555555555;
        if ((ulong)(lVar11 * -0x5555555555555555) < 0xaaaaaaaaaaaaaaa) {
          uVar12 = lVar11 * 0x5555555555555556;
          uVar18 = uVar10;
          if (uVar10 <= uVar12) {
            uVar18 = uVar12;
          }
          if (uVar18 != 0) goto LAB_0049788c;
          pvVar5 = (void *)0x0;
        }
        else {
LAB_0049788c:
                    /* try { // try from 00497894 to 00497897 has its CatchHandler @ 00497bf0 */
          pvVar5 = (decltype(pvVar5))lift_new(uVar18 * 0xc);
        }
        puVar20 = (undefined8 *)((long)pvVar5 + ((long)sVar15 >> 2) * 4);
        *puVar20 = (undefined8)(0xffffffffffffffff);
        if (0 < (long)sVar15) {
          memcpy((void *)((long)puVar20 - sVar15),pvVar14,sVar15);
        }
        *(void **)(((unsigned char *)self) + 0xe8) = (void *)((long)puVar20 - sVar15);
        *(long *)(((unsigned char *)self) + 0xf0) = (long)puVar20 + 0xc;
        *(void **)(((unsigned char *)self) + 0xf8) = (void *)((long)pvVar5 + uVar18 * 0xc);
        if (pvVar14 != (void *)0x0) {
          lift_delete(pvVar14);
        }
      }
      else {
        *puVar20 = (undefined8)(0xffffffffffffffff);
        *(long *)(((unsigned char *)self) + 0xf0) = (long)puVar20 + 0xc;
      }
      uVar16 = uVar16 + 1;
    } while (uVar16 < *(uint *)(((unsigned char *)self) + 0x124));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x118) = 0;
                    /* try { // try from 004978ec to 00497903 has its CatchHandler @ 00497bf8 */
  ScrollModule_createLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xd0),2,6,120.0,16.0);
  iVar4 = 0;
  iVar17 = 0;
  iVar19 = 0;
  do {
    this_02 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00497954 to 00497a9b has its CatchHandler @ 00497bfc */
    pNVar6 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xd0));
    pSVar13 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_02,"camp_btn_item_list",0x2788,pNVar6);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar13,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar13,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar13,"03_sel",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar13,"04_none",0);
    CSprSSBP_StInfoSSAE_SetGroup(pSVar13,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPos(pSVar13,(float)(iVar19 * 0x254 + 0x156),(float)(iVar17 * 0x78 + 0xe8));
    CSprSSBP_StInfoSSAE_BindTouch(pSVar13,-0x125,-0x37,0x125,0x37);
    pLVar7 = (LoopScrollAttachment *)
             ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xd0));
    LoopScrollAttachment_addButton(pLVar7,pSVar13,iVar4);
    puVar20 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x108));
    if (puVar20 == *(undefined8 **)(((unsigned char *)self) + 0x110)) {
      pvVar14 = *(void **)(((unsigned char *)self) + 0x100);
      sVar15 = (long)puVar20 - (long)pvVar14;
      uVar10 = ((long)sVar15 >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar10) {
                    /* try { // try from 00497bb0 to 00497bb7 has its CatchHandler @ 00497bc8 */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar11 = (long)*(undefined8 **)(((unsigned char *)self) + 0x110) - (long)pvVar14 >> 3;
      uVar18 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar11 * -0x5555555555555555) < 0x555555555555555) {
        uVar12 = lVar11 * 0x5555555555555556;
        uVar18 = uVar10;
        if (uVar10 <= uVar12) {
          uVar18 = uVar12;
        }
        if (uVar18 != 0) goto LAB_00497a90;
        pvVar5 = (void *)0x0;
      }
      else {
LAB_00497a90:
        pvVar5 = (decltype(pvVar5))lift_new(uVar18 * 0x18);
      }
      puVar20 = (undefined8 *)((long)pvVar5 + ((long)sVar15 >> 3) * 8);
      *puVar20 = (undefined8)(pSVar13);
      puVar20[2] = (undefined8)(uStack_70);
      puVar20[1] = (undefined8)(local_78);
      if (0 < (long)sVar15) {
        memcpy((void *)((long)puVar20 - sVar15),pvVar14,sVar15);
      }
      *(void **)(((unsigned char *)self) + 0x100) = (void *)((long)puVar20 - sVar15);
      *(undefined8 **)(((unsigned char *)self) + 0x108) = puVar20 + 3;
      *(void **)(((unsigned char *)self) + 0x110) = (void *)((long)pvVar5 + uVar18 * 0x18);
      if (pvVar14 != (void *)0x0) {
        lift_delete(pvVar14);
      }
    }
    else {
      *puVar20 = (undefined8)(pSVar13);
      puVar20[2] = (undefined8)(uStack_70);
      puVar20[1] = (undefined8)(local_78);
      *(undefined8 **)(((unsigned char *)self) + 0x108) = puVar20 + 3;
    }
    iVar4 = iVar4 + 1;
    if (iVar19 < 1) {
      iVar19 = iVar19 + 1;
    }
    else {
      iVar17 = iVar17 + 1;
      iVar19 = 0;
    }
    if (iVar4 == 0xc) {
                    /* try { // try from 00497af8 to 00497b2b has its CatchHandler @ 00497be8 */
      CMenuCampItemUse_ChangeScreen(self,1,0);
      if (*(float *)(((unsigned char *)param_1) + 0x1bc) != 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x118) = 0;
        pLVar7 = (LoopScrollAttachment *)
                 ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xd0));
        LoopScrollAttachment_attachPos(pLVar7,*(float *)(((unsigned char *)param_1) + 0x1bc));
                    /* try { // try from 00497b30 to 00497b57 has its CatchHandler @ 00497bec */
        pLVar7 = (LoopScrollAttachment *)
                 ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xd0));
        uVar10 = (decltype(uVar10))LoopScrollAttachment_checkChangeEvent(pLVar7);
        if ((uVar10 & 1) != 0) {
          pLVar7 = (LoopScrollAttachment *)
                   ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xd0));
          iVar4 = LoopScrollAttachment_getChangeCount(pLVar7);
          *(int *)(((unsigned char *)self) + 0x118) = iVar4 << 1;
        }
        CMenuCampItemUse_buttonUpdate(self);
      }
      *(undefined4 *)(((unsigned char *)param_1) + 0x1bc) = 0;
      *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0xffffffff;
      *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xe4) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar2 + 0x28) != lVar9) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampItemUse_CMenuCampItemUse(0x397480UL, (void *)static_cast<void (*)(CMenuCampItemUse *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemUse_CMenuCampItemUse));
