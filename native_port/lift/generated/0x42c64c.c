#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitTitle @ 0x42c64c

/* CMenuOption_InitTitle() */

void __thiscall CMenuOption_InitTitle(CMenuOption *self)

{
  CMenuOption *pCVar1;
  long lVar2;
  undefined *puVar3;
  undefined4 uVar4;
  CSprSSBP *this_00;
  CSSBPManager *pCVar5;
  StInfoSSAE *this_01;
  long lVar6;
  float fVar7;
  undefined8 local_60;
  long local_58;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042c694 to 0042c697 has its CatchHandler @ 0042c7e8 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar3 = pCVar5;
  }
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(pCVar5);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
  local_60 = (decltype(local_60))lift_load(&DAT_009dd438, 0, 8);
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042c6c8 to 0042c6cb has its CatchHandler @ 0042c7e4 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar3 = pCVar5;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,0);
  pCVar1 = (CMenuOption *)(((unsigned char *)self) + 0xf0);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuOptionPosTbl_title_00bc3730, 0, 8),(StInfoSSAE **)pCVar1,0xb,
             (void *)0x0,(StAutoBindOption *)&local_60);
  lVar6 = 0;
  this_01 = (StInfoSSAE *)(*(StInfoSSAE **)pCVar1);
  while( true ) {
    if (this_01 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(this_01,*(int *)(((unsigned char *)self) + 0x60));
      if ((int)lVar6 - 1U < 6) {
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_01,1,false);
        *(undefined2 *)(((unsigned char *)this_01) + 5) = 0x101;
        CSprSSBP_StInfoSSAE_SetPrio(this_01,0x2788);
      }
      else if ((int)lVar6 == 10) {
        fVar7 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
        CSprSSBP_StInfoSSAE_SetPos(this_01,fVar7,40.0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_01,1,false);
        *(undefined2 *)(((unsigned char *)this_01) + 5) = 0x101;
      }
    }
    lVar6 = lVar6 + 1;
    if (lVar6 == 0xb) break;
    this_01 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)pCVar1) + lVar6 * 8));
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),false);
  if (*(char *)(*(long *)(((unsigned char *)self) + 0x128) + 5) != '\0') {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x128) + 6) = 0;
  }
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0;
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOption_InitTitle(0x32c64cUL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_InitTitle));
