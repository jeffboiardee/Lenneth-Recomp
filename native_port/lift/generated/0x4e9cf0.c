#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawFrameBufferTexEnd @ 0x4e9cf0

/* XpTexClutMgr_Impl_drawFrameBufferTexEnd() */

void __thiscall XpTexClutMgr_Impl_drawFrameBufferTexEnd(XpTexClutMgr_Impl *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb0) = 0;
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_drawFrameBufferTexEnd(0x3e9cf0UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_drawFrameBufferTexEnd));
