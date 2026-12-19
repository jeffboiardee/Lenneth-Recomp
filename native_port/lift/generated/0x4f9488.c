#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~PageWaitButton @ 0x4f9488

/* PageWaitButton_dtor() */

void __thiscall PageWaitButton_dtor(PageWaitButton *self)

{
  undefined *puVar1;
  CSprSSBP *this_00;
  CSSBPManager *this_01;
  
  if (*(StInfoSSAE **)self != (StInfoSSAE *)0x0) {
                    /* try { // try from 004f94a4 to 004f94cb has its CatchHandler @ 004f9510 */
    CSprSSBP_StInfoSSAE_Stop(*(StInfoSSAE **)self);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)self,false);
    puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_01 == (CSSBPManager *)0x0) {
      this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004f94d0 to 004f94d3 has its CatchHandler @ 004f94fc */
      CSSBPManager_CSSBPManager(this_01);
      *(CSSBPManager **)puVar1 = this_01;
    }
                    /* try { // try from 004f94d8 to 004f94eb has its CatchHandler @ 004f9510 */
    this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_01,8);
    CSprSSBP_DestroySSAE(this_00,*(StInfoSSAE **)self);
  }
  return;
}


static lift_fn_register lift_reg_PageWaitButton_dtor(0x3f9488UL, (void *)static_cast<void (*)(PageWaitButton *)>(&PageWaitButton_dtor));
