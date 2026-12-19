#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// UnLoadSSBP @ 0x3e3d5c

/* CSSBPManager_UnLoadSSBP(int) */

undefined8 __thiscall CSSBPManager_UnLoadSSBP(CSSBPManager *self,int param_1)

{
  undefined8 uVar1;
  CSprSSBP *this_00;
  
  if (((uint)param_1 < 0xc) &&
     (this_00 = *(CSprSSBP **)(((unsigned char *)self) + (long)param_1 * 8), this_00 != (CSprSSBP *)0x0)) {
    CSprSSBP_dtor(this_00);
    lift_delete(this_00);
    uVar1 = 1;
    *(undefined8 *)(((unsigned char *)self) + (long)param_1 * 8) = 0;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


static lift_fn_register lift_reg_CSSBPManager_UnLoadSSBP(0x2e3d5cUL, (void *)static_cast<undefined8 (*)(CSSBPManager *, int)>(&CSSBPManager_UnLoadSSBP));
