#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~XpTexClutMgr_Impl @ 0x4e7618

/* XpTexClutMgr_Impl_dtor() */

void __thiscall XpTexClutMgr_Impl_dtor__0x4e7618(XpTexClutMgr_Impl *self)

{
  XpTexClutMgr_Impl_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_dtor(0x3e7618UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_dtor__0x4e7618));
