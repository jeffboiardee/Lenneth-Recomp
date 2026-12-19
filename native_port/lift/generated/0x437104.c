#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x437104

/* CMenuDLC_Draw() */

void __thiscall CMenuDLC_Draw(CMenuDLC *self)

{
  undefined *puVar1;
  CSSBPManager *this_00;
  float fVar2;
  float fVar3;
  
  fVar3 = -0.05;
  if (((unsigned char *)self)[0x250] != (unsigned char)0x0) {
    fVar3 = 0.05;
  }
  fVar3 = *(float *)(((unsigned char *)self) + 0x260) + fVar3;
  *(float *)(((unsigned char *)self) + 0x260) = fVar3;
  fVar2 = 1.0;
  if ((fVar3 <= 1.0) && (fVar2 = 0.0, 0.0 <= fVar3)) {
    fVar2 = fVar3;
  }
  *(float *)(((unsigned char *)self) + 0x260) = fVar2;
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),fVar2);
  if (*(long **)(((unsigned char *)self) + 600) == (long *)0x0) {
    fVar3 = 1.0 - *(float *)(((unsigned char *)self) + 0x50);
  }
  else {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 600) + 0x20), *(long **)(((unsigned char *)self) + 600));
    fVar3 = 1.0 - *(float *)(((unsigned char *)self) + 0x50);
    if (*(long *)(((unsigned char *)self) + 600) != 0) {
      fVar3 = fVar3 * *(float *)(*(long *)(((unsigned char *)self) + 600) + 0x50);
    }
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004371d0 to 004371d3 has its CatchHandler @ 00437210 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
  *(float *)(((unsigned char *)this_00) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = fVar3;
  return;
}


static lift_fn_register lift_reg_CMenuDLC_Draw(0x337104UL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_Draw));
