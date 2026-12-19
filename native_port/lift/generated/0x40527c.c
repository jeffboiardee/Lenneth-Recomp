#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x40527c

/* ss_SS5Manager_update() */

void __thiscall ss_SS5Manager_update(SS5Manager *self)

{
  long *plVar1;
  long lVar2;
  
  if (((unsigned char *)self)[0x2c] != (unsigned char)0x0) {
    if (0 < *(int *)(((unsigned char *)self) + 0x28)) {
      lVar2 = 0;
      do {
        plVar1 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x10) + lVar2 * 8));
        lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
        lift_icall((void *)(*plVar1 + 0x268), plVar1,0);
        lVar2 = lVar2 + 1;
      } while (lVar2 < *(int *)(((unsigned char *)self) + 0x28));
    }
    *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2c) = 0x0;
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_update(0x30527cUL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_update));
