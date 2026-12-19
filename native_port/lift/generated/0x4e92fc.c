#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// texVboBuf @ 0x4e92fc

/* XpTexClutMgr_Impl_texVboBuf() */

XpTexClutMgr_Impl * __thiscall XpTexClutMgr_Impl_texVboBuf(XpTexClutMgr_Impl *self)

{
  return (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xf4c60);
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_texVboBuf(0x3e92fcUL, (void *)static_cast<XpTexClutMgr_Impl * (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_texVboBuf));
