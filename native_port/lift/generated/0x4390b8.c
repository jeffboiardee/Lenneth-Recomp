#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuOptionPropHelp @ 0x4390b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionPropHelp_CMenuOptionPropHelp(int) */

void __thiscall CMenuOptionPropHelp_CMenuOptionPropHelp(CMenuOptionPropHelp *self,int param_1)

{
  void *this_00
  ;
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined4 uVar9;
  CSprSSBP *this_01;
  CSSBPManager *pCVar10;
  CMenuOptionPropHelp *pCVar11;
  long lVar12;
  StInfoSSAE *this_02;
  float fVar13;
  undefined8 local_68;
  undefined4 uStack_60;
  uint uStack_5c;
  long local_58;
  
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009dd348, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009dd340, 0, 8);
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc4e40, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar3;
  *(undefined **)self = puVar5 + 0x10;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x108) = 0;
  this_00 = (void
             *)(((unsigned char *)self) + 0xf0);
  *(undefined2 *)(((unsigned char *)self) + 0x10c) = 0x101;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 0043914c to 0043916f has its CatchHandler @ 004397e8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar10 == (CSSBPManager *)0x0) {
    pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00439174 to 00439177 has its CatchHandler @ 004397cc */
    CSSBPManager_CSSBPManager(pCVar10);
    *(CSSBPManager **)puVar5 = pCVar10;
  }
                    /* try { // try from 0043917c to 00439197 has its CatchHandler @ 004397e8 */
  uVar9 = (decltype(uVar9))CSSBPManager_CreateGroup(pCVar10);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar9;
  pCVar10 = (CSSBPManager *)(*(CSSBPManager **)puVar5);
  if (pCVar10 == (CSSBPManager *)0x0) {
    pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043919c to 0043919f has its CatchHandler @ 004397c8 */
    CSSBPManager_CSSBPManager(pCVar10);
    *(CSSBPManager **)puVar5 = pCVar10;
  }
                    /* try { // try from 004391a4 to 004391cf has its CatchHandler @ 004397e8 */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar10,0);
  pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuOptionPropHelpPosTbl_00bc20d8, 0, 8),(StInfoSSAE **)pCVar11,0x10
             ,(void *)0x0,(StAutoBindOption *)0x0);
  lVar12 = 0;
  do {
                    /* try { // try from 004391dc to 004391eb has its CatchHandler @ 00439800 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)pCVar11) + lVar12),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)pCVar11) + lVar12),0x2711);
    lVar12 = lVar12 + 8;
  } while (lVar12 != 0x80);
                    /* try { // try from 004391fc to 0043924f has its CatchHandler @ 004397e8 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar11,1,false);
  this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar13 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_02,fVar13,40.0);
  *(undefined2 *)(*(StInfoSSAE **)((unsigned char *)pCVar11) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar11,0x2788);
  *(int *)(((unsigned char *)self) + 0x108) = param_1;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),param_1,false);
                    /* try { // try from 00439254 to 004392df has its CatchHandler @ 004397ec */
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xc0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 200),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),false);
  puVar8 = (decltype(puVar8))lift_load(&PTR_helpText2_6_00bc3238, 0, 8);
  puVar7 = (decltype(puVar7))lift_load(&PTR_helpText2_5_00bc2570, 0, 8);
  puVar6 = (decltype(puVar6))lift_load(&PTR_helpText2_7_00bc17e8, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_helpText2_2_00bc00b0, 0, 8);
  switch(*(undefined4 *)(((unsigned char *)self) + 0x108)) {
  case 0:
                    /* try { // try from 00439308 to 0043935f has its CatchHandler @ 004397e4 */
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),true);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x80) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2788);
    puVar5 = (decltype(puVar5))lift_load(&PTR_helpText2_1_00bc57a0, 0, 8);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x80),(char *)0x0,*(undefined8 *)lift_load(&PTR_helpText2_1_00bc57a0, 0, 8)
              );
    FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x80) + 0x8d8),-1.0);
    uStack_60 = 0;
    local_68 = *(undefined8 *)(((unsigned char *)self) + 0x80);
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
    if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
                    /* try { // try from 0043965c to 00439787 has its CatchHandler @ 004397e4 */
      lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
    }
    else {
      puVar1[1] = (undefined8)((ulong)uStack_5c << 0x20);
      *puVar1 = (undefined8)(local_68);
      *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
    }
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),true);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x88),(char *)0x0,*(undefined8 *)(puVar5 + 8));
    FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x88) + 0x8d8),-1.0);
    uStack_60 = 1;
    local_68 = *(undefined8 *)(((unsigned char *)self) + 0x88);
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
    if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
      lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
    }
    else {
      puVar1[1] = (undefined8)(CONCAT44(uStack_5c,1));
      *puVar1 = (undefined8)(local_68);
      *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
    }
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),true);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x90),(char *)0x0,*(undefined8 *)(puVar5 + 0x10));
    FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x90) + 0x8d8),-1.0);
    uStack_60 = 2;
    local_68 = *(undefined8 *)(((unsigned char *)self) + 0x90);
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
    if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
      lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
    }
    else {
      puVar1[1] = (undefined8)(CONCAT44(uStack_5c,2));
      *puVar1 = (undefined8)(local_68);
      *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
    }
    break;
  case 1:
    lVar12 = 0;
    pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)self) + 0x80);
    do {
                    /* try { // try from 00439480 to 004394ef has its CatchHandler @ 004397f8 */
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar11,true);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar11,1,false);
      *(undefined2 *)(*(long *)((unsigned char *)pCVar11) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar11,0x2788);
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)pCVar11,(char *)0x0,*(undefined8 *)(puVar5 + lVar12 * 8));
      FLabel_addPositionY(*(FLabel **)(*(long *)((unsigned char *)pCVar11) + 0x8d8),-1.0);
      uStack_60 = (undefined4)lVar12;
      local_68 = *(undefined8 *)pCVar11;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
      if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
        lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
      }
      else {
        puVar1[1] = (undefined8)(CONCAT44(uStack_5c,uStack_60));
        *puVar1 = (undefined8)(local_68);
        *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
      }
      lVar12 = lVar12 + 1;
      pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)pCVar11) + 8);
    } while (lVar12 != 4);
    break;
  case 4:
    lVar12 = 0;
    pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)self) + 0x80);
    do {
                    /* try { // try from 004393cc to 0043943b has its CatchHandler @ 004397fc */
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar11,true);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar11,1,false);
      *(undefined2 *)(*(long *)((unsigned char *)pCVar11) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar11,0x2788);
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)pCVar11,(char *)0x0,*(undefined8 *)(puVar7 + lVar12 * 8));
      FLabel_addPositionY(*(FLabel **)(*(long *)((unsigned char *)pCVar11) + 0x8d8),-1.0);
      uStack_60 = (undefined4)lVar12;
      local_68 = *(undefined8 *)pCVar11;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
      if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
        lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
      }
      else {
        puVar1[1] = (undefined8)(CONCAT44(uStack_5c,uStack_60));
        *puVar1 = (undefined8)(local_68);
        *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
      }
      lVar12 = lVar12 + 1;
      pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)pCVar11) + 8);
    } while (lVar12 != 5);
    break;
  case 5:
    lVar12 = 0;
    pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)self) + 0x80);
    do {
                    /* try { // try from 00439534 to 004395a3 has its CatchHandler @ 004397f4 */
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar11,true);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar11,1,false);
      *(undefined2 *)(*(long *)((unsigned char *)pCVar11) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar11,0x2788);
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)pCVar11,(char *)0x0,*(undefined8 *)(puVar8 + lVar12 * 8));
      FLabel_addPositionY(*(FLabel **)(*(long *)((unsigned char *)pCVar11) + 0x8d8),-1.0);
      uStack_60 = (undefined4)lVar12;
      local_68 = *(undefined8 *)pCVar11;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
      if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
        lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
      }
      else {
        puVar1[1] = (undefined8)(CONCAT44(uStack_5c,uStack_60));
        *puVar1 = (undefined8)(local_68);
        *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
      }
      lVar12 = lVar12 + 1;
      pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)pCVar11) + 8);
    } while (lVar12 != 0xc);
    break;
  case 6:
    lVar12 = 0;
    pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)self) + 0x80);
    do {
                    /* try { // try from 004395e8 to 00439657 has its CatchHandler @ 004397f0 */
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar11,true);
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar11,1,false);
      *(undefined2 *)(*(long *)((unsigned char *)pCVar11) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar11,0x2788);
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)pCVar11,(char *)0x0,*(undefined8 *)(puVar6 + lVar12 * 8));
      FLabel_addPositionY(*(FLabel **)(*(long *)((unsigned char *)pCVar11) + 0x8d8),-1.0);
      uStack_60 = (undefined4)lVar12;
      local_68 = *(undefined8 *)pCVar11;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
      if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
        lift_vector_push_back<CMenuOptionPropHelp::BUTTONS>(this_00,(BUTTONS *)&local_68);
      }
      else {
        puVar1[1] = (undefined8)(CONCAT44(uStack_5c,uStack_60));
        *puVar1 = (undefined8)(local_68);
        *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar1 + 2;
      }
      lVar12 = lVar12 + 1;
      pCVar11 = (CMenuOptionPropHelp *)(((unsigned char *)pCVar11) + 8);
    } while (lVar12 != 7);
  }
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOptionPropHelp_CMenuOptionPropHelp(0x3390b8UL, (void *)static_cast<void (*)(CMenuOptionPropHelp *, int)>(&CMenuOptionPropHelp_CMenuOptionPropHelp));
