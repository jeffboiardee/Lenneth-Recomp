#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeLoadLogo @ 0x422b74

/* CVPDataBase_removeLoadLogo() */

void CVPDataBase_removeLoadLogo(void)

{
  undefined *puVar1;
  CSprSSBP *self;
  CSSBPManager *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  if ((StInfoSSAE *)lift_load(&DAT_00c23d60, 0, 8) != (StInfoSSAE *)0x0) {
    this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_00 == (CSSBPManager *)0x0) {
      this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00422bac to 00422baf has its CatchHandler @ 00422bdc */
      CSSBPManager_CSSBPManager(this_00);
      *(CSSBPManager **)puVar1 = this_00;
    }
    self = (CSprSSBP *)CSSBPManager_GetSSBP(this_00,7);
    CSprSSBP_DestroySSAE(self,lift_load_arg(&DAT_00c23d60));
    *(uint64_t *)&DAT_00c23d60 = (uint64_t)((StInfoSSAE *)0x0);
  }
  return;
}


static lift_fn_register lift_reg_CVPDataBase_removeLoadLogo(0x322b74UL, (void *)static_cast<void (*)()>(&CVPDataBase_removeLoadLogo));
