#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x431a6c

/* CMenuLibrary_Draw() */

void __thiscall CMenuLibrary_Draw(CMenuLibrary *self)

{
  undefined *puVar1;
  long *plVar2;
  CSSBPManager *this_00;
  float fVar3;
  
  fVar3 = *(float *)(((unsigned char *)self) + 0x124);
  if (((unsigned char *)self)[0x121] == (unsigned char)0x0) {
    fVar3 = fVar3 + (0.0 - fVar3) / 10.0 + -0.01;
    *(float *)(((unsigned char *)self) + 0x124) = fVar3;
    if (fVar3 < 0.0) {
      fVar3 = 0.0;
      *(undefined4 *)(((unsigned char *)self) + 0x124) = 0;
    }
  }
  else {
    fVar3 = fVar3 + (1.0 - fVar3) / 10.0 + 0.01;
    *(float *)(((unsigned char *)self) + 0x124) = fVar3;
    if (1.0 < fVar3) {
      fVar3 = 1.0;
      *(undefined4 *)(((unsigned char *)self) + 0x124) = 0x3f800000;
    }
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00431b24 to 00431b27 has its CatchHandler @ 00431b9c */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
    fVar3 = *(float *)(((unsigned char *)self) + 0x124);
  }
  *(float *)(((unsigned char *)this_00) + (long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x6c) = fVar3;
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x108));
  if ((((plVar2 == (long *)0x0) && (plVar2 = *(long **)(((unsigned char *)self) + 0x110), plVar2 == (long *)0x0)) &&
      (plVar2 = *(long **)(((unsigned char *)self) + 0x118), plVar2 == (long *)0x0)) &&
     (plVar2 = *(long **)(((unsigned char *)self) + 0xa0), plVar2 == (long *)0x0)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00431b88. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar2 + 0x20), (void *)plVar2);
  return;
}


static lift_fn_register lift_reg_CMenuLibrary_Draw(0x331a6cUL, (void *)static_cast<void (*)(CMenuLibrary *)>(&CMenuLibrary_Draw));
