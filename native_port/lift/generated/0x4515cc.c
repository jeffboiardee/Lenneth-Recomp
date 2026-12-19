#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenWinMenu @ 0x4515cc

/* CMenuBattleMain_OpenWinMenu() */

void __thiscall CMenuBattleMain_OpenWinMenu(CMenuBattleMain *self)

{
  CMenuBattleWinMain *this_00;
  long lVar1;
  
  if (*(long **)(((unsigned char *)self) + 0x78) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x78) + 8), *(long **)(((unsigned char *)self) + 0x78));
    *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  }
  this_00 = (CMenuBattleWinMain *)(lift_new(0x120));
                    /* try { // try from 00451600 to 00451603 has its CatchHandler @ 0045166c */
  CMenuBattleWinMain_CMenuBattleWinMain(this_00);
  *(CMenuBattleWinMain **)(((unsigned char *)self) + 0x78) = this_00;
  CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)this_00) + 8));
  lVar1 = *(long *)(((unsigned char *)self) + 0x78);
  *(undefined4 *)(lVar1 + 0x54) = 0;
  if (*(float *)(lVar1 + 0x50) == 1.0) {
    *(undefined4 *)(lVar1 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar1 + 0x4c) = 1;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 0x178) = 0;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 0x178) = 0;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xb0) + 0x178) = 0;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xb8) + 0x178) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuBattleMain_OpenWinMenu(0x3515ccUL, (void *)static_cast<void (*)(CMenuBattleMain *)>(&CMenuBattleMain_OpenWinMenu));
