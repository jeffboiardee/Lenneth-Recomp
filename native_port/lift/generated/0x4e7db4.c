#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawBegin @ 0x4e7db4

/* XpTexClutMgr_Impl_drawBegin() */

void __thiscall XpTexClutMgr_Impl_drawBegin(XpTexClutMgr_Impl *self)

{
  glGetIntegerv(0x8ca6,((unsigned char *)self) + 0xf4cc0);
  glGetError();
  glBindBuffer(0x8892,0);
  glGetError();
  glUseProgram(0);
  glGetError();
  *(undefined4 *)(((unsigned char *)self) + 0xf4cb0) = 0;
  glActiveTexture(0x84c1);
  glGetError();
  glGetIntegerv(0x8069,((unsigned char *)self) + 0xf4cc8);
  glGetError();
  glActiveTexture(0x84c0);
  glGetError();
  glGetIntegerv(0x8069,((unsigned char *)self) + 0xf4cc4);
  glGetError();
  glBindTexture(0xde1,0);
  glGetError();
  *(undefined4 *)(((unsigned char *)self) + 0xf4cb4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb8) = 0;
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_drawBegin(0x3e7db4UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_drawBegin));
