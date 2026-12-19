#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsActiveWindow @ 0x426d74

/* CMenuBase_IsActiveWindow(int) */

bool __thiscall CMenuBase_IsActiveWindow(CMenuBase *self,int param_1)

{
  undefined *puVar1;
  CMenuManager *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  if (param_1 < 0) {
    param_1 = *(int *)(((unsigned char *)self) + 8);
  }
  this_00 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
  if (this_00 == (CMenuManager *)0x0) {
    this_00 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00426dac to 00426daf has its CatchHandler @ 00426dd0 */
    CMenuManager_CMenuManager(this_00);
    *(CMenuManager **)puVar1 = this_00;
  }
  return *(int *)(((unsigned char *)this_00) + 0x2c) == param_1;
}


static lift_fn_register lift_reg_CMenuBase_IsActiveWindow(0x326d74UL, (void *)static_cast<bool (*)(CMenuBase *, int)>(&CMenuBase_IsActiveWindow));
