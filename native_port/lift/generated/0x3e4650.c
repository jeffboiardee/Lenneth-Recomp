#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unLoad @ 0x3e4650

/* CSprSSBP_unLoad() */

undefined8 __thiscall CSprSSBP_unLoad(CSprSSBP *self)

{
  long lVar1;
  long lVar2;
  
  if (((unsigned char *)self)[0x91] != (unsigned char)0x0) {
    lVar1 = 0;
    lVar2 = 0x94;
    do {
      if ((StInfoSSAE *)(*(long *)((unsigned char *)self) + lVar1) != (StInfoSSAE *)0x0) {
        StInfoSSAE_Clean((StInfoSSAE *)(*(long *)((unsigned char *)self) + lVar1));
        *(int *)(((unsigned char *)self) + 8) = *(int *)(((unsigned char *)self) + 8) + -1;
      }
      lVar2 = lVar2 + -1;
      lVar1 = lVar1 + 0x3138;
    } while (lVar2 != 0);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x91) = 0x0;
  }
  return 0;
}


static lift_fn_register lift_reg_CSprSSBP_unLoad(0x2e4650UL, (void *)static_cast<undefined8 (*)(CSprSSBP *)>(&CSprSSBP_unLoad));
