#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ButtonDataMgr @ 0x4ad370

/* WindowManager_ButtonDataMgr_dtor() */

void __thiscall WindowManager_ButtonDataMgr_dtor(ButtonDataMgr *self)

{
  void *pvVar1;
  
                    /* try { // try from 004ad380 to 004ad383 has its CatchHandler @ 004ad3a8 */
  cocos2d_Value_clear(self);
  pvVar1 = *(void **)(((unsigned char *)self) + 8);
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x10) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_dtor(0x3ad370UL, (void *)static_cast<void (*)(ButtonDataMgr *)>(&WindowManager_ButtonDataMgr_dtor));
