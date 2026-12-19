#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetActiveWindow @ 0x426de4

/* CMenuBase_SetActiveWindow(int) */

void __thiscall CMenuBase_SetActiveWindow(CMenuBase *self,int param_1)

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
                    /* try { // try from 00426e1c to 00426e1f has its CatchHandler @ 00426e38 */
    CMenuManager_CMenuManager(this_00);
    *(CMenuManager **)puVar1 = this_00;
  }
  *(int *)(((unsigned char *)this_00) + 0x2c) = param_1;
  return;
}


static lift_fn_register lift_reg_CMenuBase_SetActiveWindow(0x326de4UL, (void *)static_cast<void (*)(CMenuBase *, int)>(&CMenuBase_SetActiveWindow));
