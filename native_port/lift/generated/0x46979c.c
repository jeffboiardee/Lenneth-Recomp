#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0046ba40(...);
// CMenuCampItemMp @ 0x46979c

/* CMenuCampItemMp_CMenuCampItemMp(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemMp_CMenuCampItemMp(CMenuCampItemMp *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  long lVar1;
  undefined *puVar2;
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
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3980) + 0x10;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xc0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xd0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x144) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x13c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x154) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x14c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x164) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x15c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x174) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x16c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x184) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x194) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x19c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1d8) = 0xffffffff;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x29;
                    /* try { // try from 0046984c to 00469863 has its CatchHandler @ 00469fa4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Mp");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00469868 to 00469897 has its CatchHandler @ 00469f80 */
  ScrollModule_ScrollModule(this_00,340.0,428.0,0x271a,600.0,525.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xe8) = this_00;
                    /* try { // try from 0046989c to 004698c3 has its CatchHandler @ 00469fa4 */
  ScrollModule_addScrollBar(this_00,0x271a,16.0);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004698c8 to 004698cb has its CatchHandler @ 00469f68 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar2 = this_02;
  }
                    /* try { // try from 004698d0 to 0046990b has its CatchHandler @ 00469fa4 */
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
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemMpPosTbl_00bc3fc0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),8,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00469918 to 004699eb has its CatchHandler @ 00469fa0 */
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
  pSVar10 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1a8) = pSVar10;
                    /* try { // try from 004699f4 to 00469ab7 has its CatchHandler @ 00469fa4 */
  fVar18 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar10,fVar18,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x1a8) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1a8),0x2788);
  *(long *)(((unsigned char *)self) + 0x1b0) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b0),0x2788);
  *(long *)(((unsigned char *)self) + 0x1b8) = *(long *)(((unsigned char *)self) + 0x90);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1b8),0x2788);
  *(long *)(((unsigned char *)self) + 0x1c0) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c0),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c0),0x2788);
  uVar11 = *(undefined8 *)(((unsigned char *)self) + 0xa8);
                    /* try { // try from 00469ac0 to 00469ae7 has its CatchHandler @ 00469f98 */
  auVar19 = CampDataBaseManager_getMatPower(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  FUN_0046ba40(acStack_78,LIFT_LANE(auVar19, 8, 8),"%u",LIFT_LANE(auVar19, 0, 8) & 0xffffffff);
  lift_string_lift_string(((lift_string *)((char *)frame_90 + 0x0)),acStack_78);
  pvVar12 = (void *)((ulong)((lift_string *)((char *)frame_90 + 0x0)) | 1);
  if (((byte)((unsigned char *)frame_90)[0x0] & 1) != 0) {
    pvVar12 = (*((void **)((char *)frame_90 + 0x10)));
  }
                    /* try { // try from 00469afc to 00469b07 has its CatchHandler @ 00469f6c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar11,(char *)0x0,pvVar12);
  if (((byte)((unsigned char *)frame_90)[0x0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
  }
                    /* try { // try from 00469b1c to 00469ba7 has its CatchHandler @ 00469fa4 */
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa8),(char *)0x4,&DAT_00a3a3e5);
  puVar2 = (decltype(puVar2))lift_load(&PTR_ItemMpConvertMes_00bc27b8, 0, 8);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa8),(char *)0x1,
             *(undefined8 *)lift_load(&PTR_ItemMpConvertMes_00bc27b8, 0, 8));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa8),(char *)0x2,*(undefined8 *)(puVar2 + 8));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa8),(char *)0x8,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes2_00bc24c8, 0, 8));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1c8) = *(StInfoSSAE **)(((unsigned char *)self) + 0xa0);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),2,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),0x2788);
  CampDataBaseManager_getUseEquArtyItemDataItemCodeSet(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(void *)(((unsigned char *)self) + 0x140),
             (void *)(((unsigned char *)self) + 0x158),(void *)(((unsigned char *)self) + 0x170));
  uVar7 = *(long *)(((unsigned char *)self) + 0x148) - *(long *)(((unsigned char *)self) + 0x140) >> 2;
  *(int *)(((unsigned char *)self) + 0x138) = (int)uVar7;
  if ((uVar7 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x160) - *(long *)(((unsigned char *)self) + 0x158) >> 2)) {
    uVar7 = (ulong)(*(long *)(((unsigned char *)self) + 0x160) - *(long *)(((unsigned char *)self) + 0x158)) >> 2;
    *(int *)(((unsigned char *)self) + 0x138) = (int)uVar7;
  }
  iVar6 = (int)uVar7;
  if ((uVar7 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x178) - *(long *)(((unsigned char *)self) + 0x170) >> 2)) {
    iVar6 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x178) - *(long *)(((unsigned char *)self) + 0x170)) >> 2);
    *(int *)(((unsigned char *)self) + 0x138) = iVar6;
  }
  if (iVar6 != 0) {
    uVar14 = 0;
    do {
      puVar17 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x108));
      if (puVar17 == *(undefined8 **)(((unsigned char *)self) + 0x110)) {
        pvVar12 = *(void **)(((unsigned char *)self) + 0x100);
        sVar13 = (long)puVar17 - (long)pvVar12;
        uVar7 = ((long)sVar13 >> 2) * -0x5555555555555555 + 1;
        if (0x1555555555555555 < uVar7) {
                    /* try { // try from 00469f54 to 00469f5b has its CatchHandler @ 00469f60 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar8 = (long)*(undefined8 **)(((unsigned char *)self) + 0x110) - (long)pvVar12 >> 2;
        uVar16 = 0x1555555555555555;
        if ((ulong)(lVar8 * -0x5555555555555555) < 0xaaaaaaaaaaaaaaa) {
          uVar9 = lVar8 * 0x5555555555555556;
          uVar16 = uVar7;
          if (uVar7 <= uVar9) {
            uVar16 = uVar9;
          }
          if (uVar16 != 0) goto LAB_00469c8c;
          pvVar4 = (void *)0x0;
        }
        else {
LAB_00469c8c:
                    /* try { // try from 00469c94 to 00469c97 has its CatchHandler @ 00469f9c */
          pvVar4 = (decltype(pvVar4))lift_new(uVar16 * 0xc);
        }
        puVar17 = (undefined8 *)((long)pvVar4 + ((long)sVar13 >> 2) * 4);
        *puVar17 = (undefined8)(0xffffffffffffffff);
        if (0 < (long)sVar13) {
          memcpy((void *)((long)puVar17 - sVar13),pvVar12,sVar13);
        }
        *(void **)(((unsigned char *)self) + 0x100) = (void *)((long)puVar17 - sVar13);
        *(long *)(((unsigned char *)self) + 0x108) = (long)puVar17 + 0xc;
        *(void **)(((unsigned char *)self) + 0x110) = (void *)((long)pvVar4 + uVar16 * 0xc);
        if (pvVar12 != (void *)0x0) {
          lift_delete(pvVar12);
        }
      }
      else {
        *puVar17 = (undefined8)(0xffffffffffffffff);
        *(long *)(((unsigned char *)self) + 0x108) = (long)puVar17 + 0xc;
      }
      uVar14 = uVar14 + 1;
    } while (uVar14 < *(uint *)(((unsigned char *)self) + 0x138));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x130) = 0;
                    /* try { // try from 00469cec to 00469d03 has its CatchHandler @ 00469fa4 */
  ScrollModule_createLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xe8),1,7,120.0,16.0);
  iVar15 = 0;
  iVar6 = 0xe8;
  do {
    this_03 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00469d50 to 00469e7f has its CatchHandler @ 00469fb4 */
    pNVar5 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xe8));
    pSVar10 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_03,"camp_btn_item_list",0x2788,pNVar5);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"03_sel",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar10,"04_none",0);
    CSprSSBP_StInfoSSAE_SetGroup(pSVar10,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPos(pSVar10,331.0,(float)iVar6);
    CSprSSBP_StInfoSSAE_BindTouch(pSVar10,-0x125,-0x37,0x125,0x37);
    this_01 = (LoopScrollAttachment *)
              ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xe8));
    LoopScrollAttachment_addButton(this_01,pSVar10,iVar15);
    puVar17 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x120));
    if (puVar17 == *(undefined8 **)(((unsigned char *)self) + 0x128)) {
      pvVar12 = *(void **)(((unsigned char *)self) + 0x118);
      sVar13 = (long)puVar17 - (long)pvVar12;
      uVar7 = ((long)sVar13 >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar7) {
                    /* try { // try from 00469f4c to 00469f53 has its CatchHandler @ 00469f64 */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar8 = (long)*(undefined8 **)(((unsigned char *)self) + 0x128) - (long)pvVar12 >> 3;
      uVar16 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar8 * -0x5555555555555555) < 0x555555555555555) {
        uVar9 = lVar8 * 0x5555555555555556;
        uVar16 = uVar7;
        if (uVar7 <= uVar9) {
          uVar16 = uVar9;
        }
        if (uVar16 != 0) goto LAB_00469e74;
        pvVar4 = (void *)0x0;
      }
      else {
LAB_00469e74:
        pvVar4 = (decltype(pvVar4))lift_new(uVar16 * 0x18);
      }
      puVar17 = (undefined8 *)((long)pvVar4 + ((long)sVar13 >> 3) * 8);
      *puVar17 = (undefined8)(pSVar10);
      puVar17[2] = (undefined8)((*((undefined8 *)((char *)frame_90 + 0x8))));
      puVar17[1] = (undefined8)(lift_load(((lift_string *)((char *)frame_90 + 0x0)), 0, 8));
      if (0 < (long)sVar13) {
        memcpy((void *)((long)puVar17 - sVar13),pvVar12,sVar13);
      }
      *(void **)(((unsigned char *)self) + 0x118) = (void *)((long)puVar17 - sVar13);
      *(undefined8 **)(((unsigned char *)self) + 0x120) = puVar17 + 3;
      *(void **)(((unsigned char *)self) + 0x128) = (void *)((long)pvVar4 + uVar16 * 0x18);
      if (pvVar12 != (void *)0x0) {
        lift_delete(pvVar12);
      }
    }
    else {
      *puVar17 = (undefined8)(pSVar10);
      puVar17[2] = (undefined8)((*((undefined8 *)((char *)frame_90 + 0x8))));
      puVar17[1] = (undefined8)(lift_load(((lift_string *)((char *)frame_90 + 0x0)), 0, 8));
      *(undefined8 **)(((unsigned char *)self) + 0x120) = puVar17 + 3;
    }
    iVar6 = iVar6 + 0x78;
    iVar15 = iVar15 + 1;
    if (iVar6 == 0x430) {
      *(undefined4 *)(((unsigned char *)self) + 0x1d8) = 0xffffffff;
      *(undefined4 *)(((unsigned char *)self) + 0x1a0) = 0;
                    /* try { // try from 00469ee8 to 00469efb has its CatchHandler @ 00469fa4 */
      CMenuCampItemMp_ChangeScreen(self,1,0);
      *(undefined4 *)(((unsigned char *)self) + 0xf8) = 0xffffffff;
      *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampItemMp_CMenuCampItemMp(0x36979cUL, (void *)static_cast<void (*)(CMenuCampItemMp *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemMp_CMenuCampItemMp));
