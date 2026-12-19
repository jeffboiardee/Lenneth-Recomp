#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CSprSSBP @ 0x3e4594

/* CSprSSBP_dtor() */

void __thiscall CSprSSBP_dtor(CSprSSBP *self)

{
  long lVar1;
  long lVar2;
  
  if (((unsigned char *)self)[0x91] != (unsigned char)0x0) {
    lVar1 = 0;
    lVar2 = 0x94;
    do {
      if ((StInfoSSAE *)(*(long *)((unsigned char *)self) + lVar1) != (StInfoSSAE *)0x0) {
                    /* try { // try from 003e45e8 to 003e45eb has its CatchHandler @ 003e464c */
        StInfoSSAE_Clean((StInfoSSAE *)(*(long *)((unsigned char *)self) + lVar1));
        *(int *)(((unsigned char *)self) + 8) = *(int *)(((unsigned char *)self) + 8) + -1;
      }
      lVar2 = lVar2 + -1;
      lVar1 = lVar1 + 0x3138;
    } while (lVar2 != 0);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x91) = 0x0;
  }
  lVar1 = *(long *)self;
  if (lVar1 != 0) {
    lVar2 = *(long *)(lVar1 + -8);
    if (lVar2 != 0) {
      lVar2 = lVar2 * 0x3138;
      do {
                    /* try { // try from 003e461c to 003e461f has its CatchHandler @ 003e4648 */
        StInfoSSAE_Clean((StInfoSSAE *)(lVar1 + -0x3138 + lVar2));
        lVar2 = lVar2 + -0x3138;
      } while (lVar2 != 0);
    }
    operator_delete__((long *)(lVar1 + -8));
    *(undefined8 *)self = 0;
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_dtor(0x2e4594UL, (void *)static_cast<void (*)(CSprSSBP *)>(&CSprSSBP_dtor));
