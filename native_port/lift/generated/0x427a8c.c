#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseLogo @ 0x427a8c

/* CMenuManager_CloseLogo() */

void __thiscall CMenuManager_CloseLogo(CMenuManager *self)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 8);
  if (lVar1 != 0) {
    if (*(float *)(lVar1 + 0x50) == 0.0) {
      *(undefined4 *)(lVar1 + 0x50) = 0x3dcccccd;
    }
    *(undefined1 *)(lVar1 + 0x4c) = 0;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseLogo(0x327a8cUL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseLogo));
