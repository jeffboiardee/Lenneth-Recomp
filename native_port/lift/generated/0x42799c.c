#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseTitle @ 0x42799c

/* CMenuManager_CloseTitle() */

void __thiscall CMenuManager_CloseTitle(CMenuManager *self)

{
  long lVar1;
  
  lVar1 = *(long *)self;
  if (lVar1 != 0) {
    if (*(float *)(lVar1 + 0x50) == 0.0) {
      *(undefined4 *)(lVar1 + 0x50) = 0x3dcccccd;
    }
    *(undefined1 *)(lVar1 + 0x4c) = 0;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseTitle(0x32799cUL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseTitle));
