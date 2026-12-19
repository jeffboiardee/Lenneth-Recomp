#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenCampMenu @ 0x427f70

/* CMenuManager_OpenCampMenu() */

void __thiscall CMenuManager_OpenCampMenu(CMenuManager *self)

{
  undefined4 uVar1;
  CMenuCampMain *this_00;
  
  if (*(long **)(((unsigned char *)self) + 0x18) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 8), *(long **)(((unsigned char *)self) + 0x18));
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  }
  this_00 = (CMenuCampMain *)(lift_new(0x1c8));
                    /* try { // try from 00427fa4 to 00427fa7 has its CatchHandler @ 00427fec */
  CMenuCampMain_CMenuCampMain(this_00);
  *(CMenuCampMain **)(((unsigned char *)self) + 0x18) = this_00;
  *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
  }
  uVar1 = *(undefined4 *)(((unsigned char *)this_00) + 8);
  ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = uVar1;
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenCampMenu(0x327f70UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_OpenCampMenu));
