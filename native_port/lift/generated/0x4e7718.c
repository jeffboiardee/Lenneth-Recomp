#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGlTexFilter @ 0x4e7718

/* XpTexClutMgr_Impl_setGlTexFilter() */

void __thiscall XpTexClutMgr_Impl_setGlTexFilter(XpTexClutMgr_Impl *self)

{
  undefined4 uVar1;
  
  uVar1 = 0x2600;
  if (((unsigned char *)self)[0xf4ccc] != (unsigned char)0x0) {
    uVar1 = 0x2601;
  }
  glTexParameteri(0xde1,0x2801,uVar1);
  glGetError();
  glTexParameteri(0xde1,0x2800,uVar1);
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_setGlTexFilter(0x3e7718UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_setGlTexFilter));
