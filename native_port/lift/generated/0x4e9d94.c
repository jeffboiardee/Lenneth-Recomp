#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// XpTexClutMgr_Create @ 0x4e9d94

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* XpTexClutMgr_Create() */

extern "C" XpTexClutMgr_Impl * XpTexClutMgr_Create(void)

{
  undefined *puVar1;
  XpTexClutMgr_Impl *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  self = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)lift_load(&PTR_s_instance__00bc2508, 0, 8));
  if (self == (XpTexClutMgr_Impl *)0x0) {
    self = (XpTexClutMgr_Impl *)(lift_new(0xf4cd0));
                    /* try { // try from 004e9dc0 to 004e9dc3 has its CatchHandler @ 004e9dd8 */
    XpTexClutMgr_Impl_XpTexClutMgr_Impl(self);
    *(XpTexClutMgr_Impl **)puVar1 = self;
  }
  return self;
}


static lift_fn_register lift_reg_XpTexClutMgr_Create(0x3e9d94UL, (void *)static_cast<XpTexClutMgr_Impl * (*)()>(&XpTexClutMgr_Create));
