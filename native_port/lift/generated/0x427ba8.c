#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseBattleAll @ 0x427ba8

/* CMenuManager_CloseBattleAll() */

void __thiscall CMenuManager_CloseBattleAll(CMenuManager *self)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 0x10);
  if (lVar1 != 0) {
    if (*(float *)(lVar1 + 0x50) == 0.0) {
      *(undefined4 *)(lVar1 + 0x50) = 0x3dcccccd;
    }
    *(undefined1 *)(lVar1 + 0x4c) = 0;
    if (*(long **)(((unsigned char *)self) + 0x10) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 8), *(long **)(((unsigned char *)self) + 0x10));
    }
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x0;
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseBattleAll(0x327ba8UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseBattleAll));
