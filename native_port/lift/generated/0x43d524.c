#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x43d524

/* CMenuDLCTop_Draw() */

void __thiscall CMenuDLCTop_Draw(CMenuDLCTop *self)

{
  undefined *puVar1;
  CSSBPManager *this_00;
  float fVar2;
  
  fVar2 = *(float *)(((unsigned char *)self) + 0xa4);
  if (((unsigned char *)self)[0xa1] == (unsigned char)0x0) {
    fVar2 = fVar2 + (0.0 - fVar2) / 10.0 + -0.01;
    *(float *)(((unsigned char *)self) + 0xa4) = fVar2;
    if (fVar2 < 0.0) {
      fVar2 = 0.0;
      *(undefined4 *)(((unsigned char *)self) + 0xa4) = 0;
    }
  }
  else {
    fVar2 = fVar2 + (1.0 - fVar2) / 10.0 + 0.01;
    *(float *)(((unsigned char *)self) + 0xa4) = fVar2;
    if (1.0 < fVar2) {
      fVar2 = 1.0;
      *(undefined4 *)(((unsigned char *)self) + 0xa4) = 0x3f800000;
    }
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043d5dc to 0043d5df has its CatchHandler @ 0043d63c */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
    fVar2 = *(float *)(((unsigned char *)self) + 0xa4);
  }
  *(float *)(((unsigned char *)this_00) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = fVar2;
  if (*(long **)(((unsigned char *)self) + 0x98) == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0043d628. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x98) + 0x20), *(long **)(((unsigned char *)self) + 0x98));
  return;
}


static lift_fn_register lift_reg_CMenuDLCTop_Draw(0x33d524UL, (void *)static_cast<void (*)(CMenuDLCTop *)>(&CMenuDLCTop_Draw));
