#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x4e7800

/* XpTexClutMgr_Impl_create() */

extern "C" void XpTexClutMgr_Impl_create(void)

{
  undefined *puVar1;
  XpTexClutMgr_Impl *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  if (*(long *)lift_load(&PTR_s_instance__00bc2508, 0, 8) == 0) {
    self = (XpTexClutMgr_Impl *)(lift_new(0xf4cd0));
                    /* try { // try from 004e782c to 004e782f has its CatchHandler @ 004e7840 */
    XpTexClutMgr_Impl_XpTexClutMgr_Impl(self);
    *(XpTexClutMgr_Impl **)puVar1 = self;
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_create(0x3e7800UL, (void *)static_cast<void (*)()>(&XpTexClutMgr_Impl_create));
