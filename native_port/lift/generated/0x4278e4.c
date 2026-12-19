#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenTitle @ 0x4278e4

/* CMenuManager_OpenTitle(int) */

void __thiscall CMenuManager_OpenTitle(CMenuManager *self,int param_1)

{
  undefined4 uVar1;
  CMenuTitle *this_00;
  long lVar2;
  
  if (*(long **)self != (long *)0x0) {
    lift_icall((void *)(**(long **)((unsigned char *)self) + 8), *(long **)((unsigned char *)self));
    *(undefined8 *)self = 0;
  }
  this_00 = (CMenuTitle *)(lift_new(0x188));
                    /* try { // try from 00427920 to 00427923 has its CatchHandler @ 00427988 */
  CMenuTitle_CMenuTitle(this_00);
  *(CMenuTitle **)self = this_00;
  CMenuTitle_init(this_00,param_1);
  lVar2 = *(long *)self;
  *(undefined4 *)(lVar2 + 0x54) = 0;
  if (*(float *)(lVar2 + 0x50) == 1.0) {
    *(undefined4 *)(lVar2 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar2 + 0x4c) = 1;
  uVar1 = *(undefined4 *)(*(long *)((unsigned char *)self) + 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0xffffffff;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = uVar1;
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenTitle(0x3278e4UL, (void *)static_cast<void (*)(CMenuManager *, int)>(&CMenuManager_OpenTitle));
