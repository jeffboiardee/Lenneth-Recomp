#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DestroyGroup @ 0x3e3df8

/* CSSBPManager_DestroyGroup(int) */

void __thiscall CSSBPManager_DestroyGroup(CSSBPManager *self,int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1 + 0x20;
  uVar2 = param_1 + 0x3f;
  if (-1 < (int)uVar1) {
    uVar2 = uVar1;
  }
  ((unsigned char *)self)[(long)(int)(uVar1 - (uVar2 & 0xffffffe0)) * 0x14 + 0x70] = (unsigned char)0x0;
  return;
}


static lift_fn_register lift_reg_CSSBPManager_DestroyGroup(0x2e3df8UL, (void *)static_cast<void (*)(CSSBPManager *, int)>(&CSSBPManager_DestroyGroup));
