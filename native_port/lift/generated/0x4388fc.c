#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuOptionHelp @ 0x4388fc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionHelp_CMenuOptionHelp() */

void __thiscall CMenuOptionHelp_CMenuOptionHelp(CMenuOptionHelp *self)

{
  CMenuOptionHelp *pCVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  CSprSSBP *this_00;
  CSSBPManager *pCVar6;
  StInfoSSAE *this_01;
  long lVar7;
  float fVar8;
  
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  uVar3 = (decltype(uVar3))lift_load(&_UNK_009dd348, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_DAT_009dd340, 0, 8);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1330) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0xd0) = 0x101;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xd4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 0043896c to 0043898f has its CatchHandler @ 00438bf0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00438994 to 00438997 has its CatchHandler @ 00438bdc */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 0043899c to 004389b7 has its CatchHandler @ 00438bf0 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(pCVar6);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)puVar4);
  if (pCVar6 == (CSSBPManager *)0x0) {
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004389bc to 004389bf has its CatchHandler @ 00438bd8 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 004389c4 to 004389ef has its CatchHandler @ 00438bf0 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar6,0);
  pCVar1 = (CMenuOptionHelp *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuOptionHelpPosTbl_00bc22e8, 0, 8),(StInfoSSAE **)pCVar1,0xb,
             (void *)0x0,(StAutoBindOption *)0x0);
                    /* try { // try from 004389f8 to 00438af7 has its CatchHandler @ 00438bf4 */
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar1,0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2711);
                    /* try { // try from 00438afc to 00438b3b has its CatchHandler @ 00438bf0 */
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar1,1,false);
  this_01 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar8 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_01,fVar8,40.0);
  *(undefined2 *)((unsigned char *)*(StInfoSSAE **)pCVar1 + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar1,0x2788);
  puVar4 = (decltype(puVar4))lift_load(&PTR_helpText1_00bc07b8, 0, 8);
  lVar7 = 0;
  do {
                    /* try { // try from 00438b58 to 00438ba7 has its CatchHandler @ 00438bf8 */
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + lVar7 + 0x78),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + lVar7 + 0x78) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + lVar7 + 0x78),0x2788);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + lVar7 + 0x78),(char *)0x0,*(undefined8 *)(puVar4 + lVar7)
              );
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + lVar7 + 0x78),(char *)0x1,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + lVar7 + 0x78),(char *)0x2,&DAT_00a3a3e5);
    lVar7 = lVar7 + 8;
  } while (lVar7 != 0x40);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuOptionHelp_CMenuOptionHelp(0x3388fcUL, (void *)static_cast<void (*)(CMenuOptionHelp *)>(&CMenuOptionHelp_CMenuOptionHelp));
