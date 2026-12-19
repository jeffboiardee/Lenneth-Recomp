#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenLogo @ 0x427a00

/* CMenuManager_OpenLogo() */

void __thiscall CMenuManager_OpenLogo(CMenuManager *self)

{
  CMenuMakerLogo *this_00;
  
  if (*(long **)(((unsigned char *)self) + 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 8) + 8), *(long **)(((unsigned char *)self) + 8));
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  }
  this_00 = (CMenuMakerLogo *)(lift_new(0xb0));
                    /* try { // try from 00427a34 to 00427a37 has its CatchHandler @ 00427a78 */
  CMenuMakerLogo_CMenuMakerLogo(this_00);
  *(CMenuMakerLogo **)(((unsigned char *)self) + 8) = this_00;
  *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
  }
  ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = *(undefined4 *)(((unsigned char *)this_00) + 8);
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenLogo(0x327a00UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_OpenLogo));
