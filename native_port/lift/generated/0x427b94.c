#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// StartBattleAll @ 0x427b94

/* CMenuManager_StartBattleAll() */

void __thiscall CMenuManager_StartBattleAll(CMenuManager *self)

{
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + 0x68) = 1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_StartBattleAll(0x327b94UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_StartBattleAll));
