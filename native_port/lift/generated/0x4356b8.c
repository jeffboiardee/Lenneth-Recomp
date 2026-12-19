#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuDLC @ 0x4356b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuDLC_CMenuDLC() */

void __thiscall CMenuDLC_CMenuDLC(CMenuDLC *self)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  byte bVar7;
  undefined4 uVar8;
  ScrollModule *this_00;
  CSprSSBP *this_01;
  StInfoSSAE *pSVar9;
  CDLCBoard *this_02;
  CMenuDLC *pCVar10;
  CSSBPManager *pCVar11;
  long lVar12;
  CVPDataBase *this_03;
  CMenuDLC *pCVar13;
  long lVar14;
  int iVar15;
  float fVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 local_70;
  long local_68;
  
  uVar6 = (decltype(uVar6))lift_load(&_UNK_009dd348, 0, 8);
  uVar5 = (decltype(uVar5))lift_load(&_DAT_009dd340, 0, 8);
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc4460, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar5;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 9;
                    /* try { // try from 00435728 to 004357d3 has its CatchHandler @ 00435bac */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Contents");
  *(undefined4 *)(((unsigned char *)self) + 0x1b8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_ShopTblItem_00bc16e0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x1c4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1bc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1cc) = 0;
  uVar18 = *(undefined8 *)(puVar1 + 8);
  uVar17 = *(undefined8 *)puVar1;
  uVar20 = *(undefined8 *)(puVar1 + 0x18);
  uVar19 = *(undefined8 *)(puVar1 + 0x10);
  *(undefined8 *)(((unsigned char *)self) + 0x110) = *(undefined8 *)(puVar1 + 0x20);
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = uVar18;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = uVar17;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = uVar20;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = uVar19;
  uVar18 = *(undefined8 *)(puVar1 + 0x40);
  uVar17 = *(undefined8 *)(puVar1 + 0x38);
  uVar20 = *(undefined8 *)(puVar1 + 0x30);
  uVar19 = *(undefined8 *)(puVar1 + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x138) = *(undefined8 *)(puVar1 + 0x48);
  *(undefined8 *)(((unsigned char *)self) + 0x130) = uVar18;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = uVar17;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = uVar20;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = uVar19;
  uVar18 = *(undefined8 *)(puVar1 + 0x58);
  uVar17 = *(undefined8 *)(puVar1 + 0x50);
  uVar20 = *(undefined8 *)(puVar1 + 0x68);
  uVar19 = *(undefined8 *)(puVar1 + 0x60);
  *(undefined8 *)(((unsigned char *)self) + 0x160) = *(undefined8 *)(puVar1 + 0x70);
  *(undefined8 *)(((unsigned char *)self) + 0x148) = uVar18;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = uVar17;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = uVar20;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = uVar19;
  uVar18 = *(undefined8 *)(puVar1 + 0x90);
  uVar17 = *(undefined8 *)(puVar1 + 0x88);
  uVar20 = *(undefined8 *)(puVar1 + 0x80);
  uVar19 = *(undefined8 *)(puVar1 + 0x78);
  *(undefined8 *)(((unsigned char *)self) + 0x188) = *(undefined8 *)(puVar1 + 0x98);
  *(undefined8 *)(((unsigned char *)self) + 0x180) = uVar18;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = uVar17;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = uVar20;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = uVar19;
  uVar17 = (decltype(uVar17))lift_load(&DAT_009c73e8, 0, 8);
  uVar19 = *(undefined8 *)(puVar1 + 0xa8);
  uVar18 = *(undefined8 *)(puVar1 + 0xa0);
  uVar21 = *(undefined8 *)(puVar1 + 0xb8);
  uVar20 = *(undefined8 *)(puVar1 + 0xb0);
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = *(undefined8 *)(puVar1 + 0xc0);
  *(undefined8 *)(((unsigned char *)self) + 0x198) = uVar19;
  *(undefined8 *)(((unsigned char *)self) + 400) = uVar18;
  *(undefined8 *)(((unsigned char *)self) + 0x1a8) = uVar21;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = uVar20;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = uVar17;
  CMenuDLC_getItemInfo(self);
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 004357d8 to 00435803 has its CatchHandler @ 00435b94 */
  ScrollModule_ScrollModule(this_00,494.0,394.0,0x2788,932.0,556.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xb8) = this_00;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar11 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar11 == (CSSBPManager *)0x0) {
                    /* try { // try from 00435818 to 0043581f has its CatchHandler @ 00435bac */
    pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00435824 to 00435827 has its CatchHandler @ 00435b8c */
    CSSBPManager_CSSBPManager(pCVar11);
    *(CSSBPManager **)puVar1 = pCVar11;
  }
                    /* try { // try from 0043582c to 00435833 has its CatchHandler @ 00435bac */
  uVar8 = (decltype(uVar8))CSSBPManager_CreateGroup(pCVar11);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar8;
  pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  local_70 = (decltype(local_70))lift_load(&DAT_009dd438, 0, 8);
  if (pCVar11 == (CSSBPManager *)0x0) {
                    /* try { // try from 0043584c to 00435853 has its CatchHandler @ 00435ba4 */
    pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00435858 to 0043585b has its CatchHandler @ 00435b88 */
    CSSBPManager_CSSBPManager(pCVar11);
    *(CSSBPManager **)puVar1 = pCVar11;
  }
                    /* try { // try from 00435860 to 0043588f has its CatchHandler @ 00435ba4 */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar11,0);
  puVar1 = (decltype(puVar1))lift_load(&PTR_CMenuDLCPosTbl_00bc40b0, 0, 8);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuDLCPosTbl_00bc40b0, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0x68),9,
             (void *)0x0,(StAutoBindOption *)&local_70);
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  if (pSVar9 != (StInfoSSAE *)0x0) {
                    /* try { // try from 004358a0 to 004359bb has its CatchHandler @ 00435bc0 */
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x70));
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
    fVar16 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
    CSprSSBP_StInfoSSAE_SetPos(pSVar9,fVar16,40.0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
    *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar9,0x271b);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetDisp(pSVar9,false);
  }
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetDisp(pSVar9,false);
  }
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetDisp(pSVar9,false);
  }
  pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x98));
  if (pSVar9 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
    *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar9,0x271b);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
  }
  iVar2 = *(int *)(puVar1 + 0x5d8);
  iVar3 = *(int *)(puVar1 + 0x5dc);
  lVar14 = 0;
  iVar15 = 0;
  pCVar10 = (CMenuDLC *)(((unsigned char *)self) + 0xf0);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc15a8) + 0x10;
  do {
    *(undefined8 *)(((unsigned char *)self) + lVar14 * 8 + 0xc0) = 0;
    if (*(int *)(((unsigned char *)pCVar10) + 0x18) != 0) {
                    /* try { // try from 00435a08 to 00435a7b has its CatchHandler @ 00435bc4 */
      this_02 = (CDLCBoard *)(lift_new(0x90));
      *(undefined4 *)(((unsigned char *)this_02) + 0x50) = 0x3f800000;
      *(undefined2 *)(((unsigned char *)this_02) + 0x4c) = 0;
      ((unsigned char *)this_02)[0x4e] = (unsigned char)0x1;
      *(undefined8 *)(((unsigned char *)this_02) + 0x5c) = uVar6;
      *(undefined8 *)(((unsigned char *)this_02) + 0x54) = uVar5;
      *(undefined4 *)(((unsigned char *)this_02) + 100) = 0;
      *(undefined **)this_02 = puVar1;
      *(int *)(((unsigned char *)this_02) + 0x80) = iVar15;
      ((unsigned char *)this_02)[0x84] = (unsigned char)0x0;
      *(undefined8 *)(((unsigned char *)this_02) + 0x88) = 0;
      pCVar13 = (CMenuDLC *)(((unsigned char *)self) + (long)iVar15 * 8 + 0xc0);
      *(CDLCBoard **)pCVar13 = this_02;
      CDLCBoard_Init(this_02,*(void **)(((unsigned char *)self) + 0xb8),iVar2,iVar3 + iVar15 * 0xbd,
                      *(int *)(((unsigned char *)self) + 0x60));
      lVar12 = *(long *)pCVar13;
      this_03 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (this_03 == (CVPDataBase *)0x0) {
        this_03 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435a80 to 00435a83 has its CatchHandler @ 00435bb0 */
        CVPDataBase_CVPDataBase(this_03);
        *(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) = this_03;
      }
                    /* try { // try from 00435a9c to 00435abb has its CatchHandler @ 00435bc4 */
      bVar7 = CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)this_03,(&DAT_009dded0)[lVar14]);
      *(byte *)(lVar12 + 0x84) = bVar7 & 1;
      CDLCBoard_AdjustItemInfo(*(CDLCBoard **)pCVar13,(StItemInfo *)pCVar10,*(void **)(((unsigned char *)self) + 0xb8));
      iVar15 = iVar15 + 1;
    }
    lVar14 = lVar14 + 1;
    pCVar10 = (CMenuDLC *)(((unsigned char *)pCVar10) + 0x28);
  } while (lVar14 != 5);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
                    /* try { // try from 00435ac8 to 00435aeb has its CatchHandler @ 00435ba8 */
  CMenuDLC_updateItemList(self);
  CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),true,false);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),false);
  *(undefined8 *)(((unsigned char *)self) + 600) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x250) = 0;
  if ((((*(int *)(((unsigned char *)self) + 0x108) == 0) && (*(int *)(((unsigned char *)self) + 0x130) == 0)) &&
      (*(int *)(((unsigned char *)self) + 0x158) == 0)) &&
     ((*(int *)(((unsigned char *)self) + 0x180) == 0 && (*(int *)(((unsigned char *)self) + 0x1a8) == 0)))) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x251) = 0x1;
  }
  *(undefined4 *)(((unsigned char *)self) + 0x260) = 0x3f800000;
                    /* try { // try from 00435b34 to 00435b53 has its CatchHandler @ 00435b90 */
  CSprSSBP_StInfoSSAE_BindBox(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),-0x200,-0x200,0x900,0x6d0,-0xfefeff,11000);
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuDLC_CMenuDLC(0x3356b8UL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_CMenuDLC));
