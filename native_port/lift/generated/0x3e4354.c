#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Destroy @ 0x3e4354

/* CSSBPManager_Destroy() */

void CSSBPManager_Destroy(void)

{
  undefined *puVar1;
  CSSBPManager *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  self = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (self != (CSSBPManager *)0x0) {
    CSSBPManager_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_CSSBPManager_Destroy(0x2e4354UL, (void *)static_cast<void (*)()>(&CSSBPManager_Destroy));
