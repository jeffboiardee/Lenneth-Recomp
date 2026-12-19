#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexFB @ 0x4e7fc0

/* XpTexClutMgr_Impl_setTexFB(unsigned int) */

undefined8 __thiscall XpTexClutMgr_Impl_setTexFB(XpTexClutMgr_Impl *self,uint param_1)

{
  if (*(uint *)(((unsigned char *)self) + 0xf4cb4) != param_1) {
    *(uint *)(((unsigned char *)self) + 0xf4cb4) = param_1;
    glActiveTexture(0x84c0);
    glGetError();
    glBindTexture(0xde1,param_1);
    glGetError();
  }
  return 1;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_setTexFB(0x3e7fc0UL, (void *)static_cast<undefined8 (*)(XpTexClutMgr_Impl *, uint)>(&XpTexClutMgr_Impl_setTexFB));
