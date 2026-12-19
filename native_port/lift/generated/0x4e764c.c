#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexFilterLinear @ 0x4e764c

/* XpTexClutMgr_Impl_setTexFilterLinear(bool) */

void __thiscall XpTexClutMgr_Impl_setTexFilterLinear(XpTexClutMgr_Impl *self,bool param_1)

{
  ((unsigned char *)self)[0xf4ccc] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_setTexFilterLinear(0x3e764cUL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, bool)>(&XpTexClutMgr_Impl_setTexFilterLinear));
