#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x43f018

/* CMenuCloud_Draw() */

void __thiscall CMenuCloud_Draw(CMenuCloud *self)

{
  undefined *puVar1;
  CSSBPManager *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f048 to 0043f04b has its CatchHandler @ 0043f090 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
  *(float *)(((unsigned char *)this_00) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) =
       1.0 - *(float *)(((unsigned char *)self) + 0x50);
  return;
}


static lift_fn_register lift_reg_CMenuCloud_Draw(0x33f018UL, (void *)static_cast<void (*)(CMenuCloud *)>(&CMenuCloud_Draw));
