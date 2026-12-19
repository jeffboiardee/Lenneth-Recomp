#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuNewGame @ 0x428070

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuNewGame_CMenuNewGame() */

void __thiscall CMenuNewGame_CMenuNewGame(CMenuNewGame *self)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  CSprSSBP *this_00;
  CSSBPManager *pCVar6;
  StInfoSSAE *pSVar7;
  float fVar8;
  undefined8 local_40;
  long local_38;
  
  uVar3 = (decltype(uVar3))lift_load(&_UNK_009dd348, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_DAT_009dd340, 0, 8);
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc4b78, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined **)self = puVar4 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 0xb0) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar2;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 4;
                    /* try { // try from 004280dc to 004280e7 has its CatchHandler @ 004283a8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_NewGame");
  uVar2 = (decltype(uVar2))lift_load(&DAT_009dd430, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb8) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = uVar2;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar6 == (CSSBPManager *)0x0) {
                    /* try { // try from 00428110 to 00428117 has its CatchHandler @ 004283ac */
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042811c to 0042811f has its CatchHandler @ 00428394 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 00428124 to 0042812b has its CatchHandler @ 004283ac */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(pCVar6);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  pCVar6 = (CSSBPManager *)(*(CSSBPManager **)puVar4);
  local_40 = (decltype(local_40))lift_load(&DAT_009dd438, 0, 8);
  if (pCVar6 == (CSSBPManager *)0x0) {
                    /* try { // try from 00428144 to 0042814b has its CatchHandler @ 004283b0 */
    pCVar6 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00428150 to 00428153 has its CatchHandler @ 00428390 */
    CSSBPManager_CSSBPManager(pCVar6);
    *(CSSBPManager **)puVar4 = pCVar6;
  }
                    /* try { // try from 00428158 to 0042819f has its CatchHandler @ 004283b0 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar6,0);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuNewGamePosTbl_00bc2f20, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0x68),8,
             (void *)0x0,(StAutoBindOption *)&local_40);
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar8 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar7,fVar8,40.0);
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  if (pSVar7 != (StInfoSSAE *)0x0) {
                    /* try { // try from 004281ac to 0042834b has its CatchHandler @ 004283b4 */
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,false);
    *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x70) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),*(int *)(((unsigned char *)self) + 0x60));
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,false);
    *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,true);
    *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetKeyLock(pSVar7,true,false);
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
    ((unsigned char *)pSVar7)[0x30fc] = (unsigned char)0x1;
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,true);
    *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetKeyLock(pSVar7,true,false);
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
    ((unsigned char *)pSVar7)[0x30fc] = (unsigned char)0x1;
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar7,1,true);
    *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetKeyLock(pSVar7,true,false);
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
    ((unsigned char *)pSVar7)[0x30fc] = (unsigned char)0x1;
  }
  pSVar7 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x98));
  if (pSVar7 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar7,0x2788);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
  }
                    /* try { // try from 0042834c to 00428367 has its CatchHandler @ 004283b0 */
  CMenuNewGame_updateScreen(self);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0xb4) * 8 + 0x80),false);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuNewGame_CMenuNewGame(0x328070UL, (void *)static_cast<void (*)(CMenuNewGame *)>(&CMenuNewGame_CMenuNewGame));
