#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGlTexWrap @ 0x4e7674

/* XpTexClutMgr_Impl_setGlTexWrap() */

void __thiscall XpTexClutMgr_Impl_setGlTexWrap(XpTexClutMgr_Impl *self)

{
  undefined4 uVar1;
  
  uVar1 = 0x812f;
  if (((unsigned char *)self)[0xf4ccd] != (unsigned char)0x0) {
    uVar1 = 0x2901;
  }
  glTexParameteri(0xde1,0x2802,uVar1);
  glGetError();
  glTexParameteri(0xde1,0x2803,uVar1);
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_setGlTexWrap(0x3e7674UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_setGlTexWrap));
