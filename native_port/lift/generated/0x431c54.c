#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuDLCProp @ 0x431c54

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuDLCProp_CMenuDLCProp() */

void __thiscall CMenuDLCProp_CMenuDLCProp(CMenuDLCProp *self)

{
  CMenuDLCProp *pCVar1;
  undefined *puVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  ScrollModule *this_00;
  CSprSSBP *this_01;
  CDLCPropBoard *this_02;
  int iVar9;
  CSSBPManager *pCVar10;
  StInfoSSAE *pSVar11;
  long lVar12;
  float fVar13;
  undefined8 local_70;
  long local_68;
  
  uVar7 = (decltype(uVar7))lift_load(&_UNK_009dd348, 0, 8);
  uVar6 = (decltype(uVar6))lift_load(&_DAT_009dd340, 0, 8);
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4870) + 0x10;
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_GlobalErrorNotify_00bc5748, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar6;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x200) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x208) = 0x0;
  *puVar2 = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 9;
                    /* try { // try from 00431ce0 to 00431d27 has its CatchHandler @ 004320a0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Contents");
  *(undefined4 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1d9) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x208) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1dc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1f0) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 500) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xc0) = 3;
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00431d2c to 00431d57 has its CatchHandler @ 0043208c */
  ScrollModule_ScrollModule(this_00,494.0,394.0,0x2788,932.0,556.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xd8) = this_00;
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar10 == (CSSBPManager *)0x0) {
                    /* try { // try from 00431d6c to 00431d73 has its CatchHandler @ 004320a0 */
    pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00431d78 to 00431d7b has its CatchHandler @ 00432088 */
    CSSBPManager_CSSBPManager(pCVar10);
    *(CSSBPManager **)puVar2 = pCVar10;
  }
                    /* try { // try from 00431d80 to 00431d87 has its CatchHandler @ 004320a0 */
  uVar8 = (decltype(uVar8))CSSBPManager_CreateGroup(pCVar10);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar8;
  pCVar10 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  local_70 = (decltype(local_70))lift_load(&DAT_009dd438, 0, 8);
  if (pCVar10 == (CSSBPManager *)0x0) {
                    /* try { // try from 00431da0 to 00431da7 has its CatchHandler @ 0043209c */
    pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00431dac to 00431daf has its CatchHandler @ 00432084 */
    CSSBPManager_CSSBPManager(pCVar10);
    *(CSSBPManager **)puVar2 = pCVar10;
  }
                    /* try { // try from 00431db4 to 00431de3 has its CatchHandler @ 0043209c */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar10,0);
  puVar2 = (decltype(puVar2))lift_load(&PTR_CMenuDLCPropPosTbl_00bc1a18, 0, 8);
  pCVar1 = (CMenuDLCProp *)(((unsigned char *)self) + 0x70);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuDLCPropPosTbl_00bc1a18, 0, 8),(StInfoSSAE **)pCVar1,9,
             (void *)0x0,(StAutoBindOption *)&local_70);
  if (*(StInfoSSAE **)pCVar1 != (StInfoSSAE *)0x0) {
                    /* try { // try from 00431df0 to 00431f77 has its CatchHandler @ 004320a8 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)pCVar1,*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar11 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  if (pSVar11 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar11,*(int *)(((unsigned char *)self) + 0x60));
    fVar13 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
    CSprSSBP_StInfoSSAE_SetPos(pSVar11,fVar13,40.0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar11,1,false);
    *(undefined2 *)(((unsigned char *)pSVar11) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar11,0x2712);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar11 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
  if (pSVar11 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar11,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar11,1,true);
    *(undefined2 *)(((unsigned char *)pSVar11) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar11,0x2712);
    ((unsigned char *)pSVar11)[0x30fc] = (unsigned char)0x1;
  }
  pSVar11 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
  if (pSVar11 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar11,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar11,1,true);
    *(undefined2 *)(((unsigned char *)pSVar11) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar11,0x2712);
    ((unsigned char *)pSVar11)[0x30fc] = (unsigned char)0x1;
  }
  pSVar11 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x98));
  if (pSVar11 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar11,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar11,1,true);
    *(undefined2 *)(((unsigned char *)pSVar11) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar11,0x2712);
    ((unsigned char *)pSVar11)[0x30fc] = (unsigned char)0x1;
  }
  pSVar11 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0));
  if (pSVar11 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar11,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar11,1,false);
    *(undefined2 *)(((unsigned char *)pSVar11) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar11,0x2712);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x1ec) = 0x3f800000;
  iVar3 = *(int *)(puVar2 + 0x5d8);
  iVar9 = *(int *)(puVar2 + 0x5dc);
  lVar12 = 0;
  puVar2 = (*(unsigned char **)&PTR_vtable_00bc0960) + 0x10;
  do {
                    /* try { // try from 00431f9c to 00431fe3 has its CatchHandler @ 004320ac */
    this_02 = (CDLCPropBoard *)(lift_new(0x90));
    *(undefined4 *)(((unsigned char *)this_02) + 0x50) = 0x3f800000;
    *(undefined2 *)(((unsigned char *)this_02) + 0x4c) = 0;
    ((unsigned char *)this_02)[0x4e] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)this_02) + 0x5c) = uVar7;
    *(undefined8 *)(((unsigned char *)this_02) + 0x54) = uVar6;
    *(undefined4 *)(((unsigned char *)this_02) + 100) = 0;
    *(undefined **)this_02 = puVar2;
    ((unsigned char *)this_02)[0x68] = (unsigned char)0x1;
    *(int *)(((unsigned char *)this_02) + 0x88) = (int)lVar12;
    *(CDLCPropBoard **)(((unsigned char *)self) + lVar12 * 8 + 0x150) = this_02;
    CDLCPropBoard_Init(this_02,*(void **)(((unsigned char *)self) + 0xd8),iVar3,iVar9,*(int *)(((unsigned char *)self) + 0x60));
    lVar5 = lVar12 * 8;
    lVar12 = lVar12 + 1;
    iVar9 = iVar9 + 0xbd;
    *(undefined1 *)(*(long *)(((unsigned char *)self) + lVar5 + 0x150) + 0x68) = 1;
  } while (lVar12 != 10);
                    /* try { // try from 00432000 to 0043204f has its CatchHandler @ 004320a4 */
  CSprSSBP_StInfoSSAE_BindBox(*(StInfoSSAE **)pCVar1,-0x200,-0x200,0x900,0x6d0,-0xfefeff,11000);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)pCVar1,1.0);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),false);
  *(undefined4 *)(((unsigned char *)self) + 0x1fc) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 500) = 0;
  CMenuDLCProp_updateItemList(self);
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuDLCProp_CMenuDLCProp(0x331c54UL, (void *)static_cast<void (*)(CMenuDLCProp *)>(&CMenuDLCProp_CMenuDLCProp));
