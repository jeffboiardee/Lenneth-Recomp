#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenBattleAll @ 0x427ae8

/* CMenuManager_OpenBattleAll() */

void __thiscall CMenuManager_OpenBattleAll(CMenuManager *self)

{
  CMenuBattleMain *this_00;
  long lVar1;
  
  if (*(long **)(((unsigned char *)self) + 0x10) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 8), *(long **)(((unsigned char *)self) + 0x10));
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x1;
  this_00 = (CMenuBattleMain *)(lift_new(0x210));
                    /* try { // try from 00427b24 to 00427b27 has its CatchHandler @ 00427b80 */
  CMenuBattleMain_CMenuBattleMain(this_00);
  *(CMenuBattleMain **)(((unsigned char *)self) + 0x10) = this_00;
  lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x10), this_00);
  lVar1 = *(long *)(((unsigned char *)self) + 0x10);
  *(undefined4 *)(lVar1 + 0x54) = 0;
  if (*(float *)(lVar1 + 0x50) == 1.0) {
    *(undefined4 *)(lVar1 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar1 + 0x4c) = 1;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + 8);
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenBattleAll(0x327ae8UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_OpenBattleAll));
