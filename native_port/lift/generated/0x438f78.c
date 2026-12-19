#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x438f78

/* CMenuOptionHelp_Draw() */

void __thiscall CMenuOptionHelp_Draw(CMenuOptionHelp *self)

{
  undefined *puVar1;
  CSSBPManager *this_00;
  float fVar2;
  
  fVar2 = *(float *)(((unsigned char *)self) + 0xd4);
  if (((unsigned char *)self)[0xd1] == (unsigned char)0x0) {
    fVar2 = fVar2 + (0.0 - fVar2) / 10.0 + -0.01;
    *(float *)(((unsigned char *)self) + 0xd4) = fVar2;
    if (fVar2 < 0.0) {
      fVar2 = 0.0;
      *(undefined4 *)(((unsigned char *)self) + 0xd4) = 0;
    }
  }
  else {
    fVar2 = fVar2 + (1.0 - fVar2) / 10.0 + 0.01;
    *(float *)(((unsigned char *)self) + 0xd4) = fVar2;
    if (1.0 < fVar2) {
      fVar2 = 1.0;
      *(undefined4 *)(((unsigned char *)self) + 0xd4) = 0x3f800000;
    }
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00439030 to 00439033 has its CatchHandler @ 004390a4 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
    fVar2 = *(float *)(((unsigned char *)self) + 0xd4);
  }
  *(float *)(((unsigned char *)this_00) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = fVar2;
  if (*(long **)(((unsigned char *)self) + 0xc0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xc0) + 0x20), *(long **)(((unsigned char *)self) + 0xc0));
  }
  if (*(long **)(((unsigned char *)self) + 200) == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00439090. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 200) + 0x20), *(long **)(((unsigned char *)self) + 200));
  return;
}


static lift_fn_register lift_reg_CMenuOptionHelp_Draw(0x338f78UL, (void *)static_cast<void (*)(CMenuOptionHelp *)>(&CMenuOptionHelp_Draw));
