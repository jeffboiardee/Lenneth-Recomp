#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// basicAction @ 0x426be0

/* CMenuBase_basicAction() */

undefined1 __thiscall CMenuBase_basicAction(CMenuBase *self)

{
  float fVar1;
  
  if (((unsigned char *)self)[0x4d] != (unsigned char)0x0) {
    fVar1 = *(float *)(((unsigned char *)self) + 0x50);
    if (((unsigned char *)self)[0x4c] == (unsigned char)0x0) {
      fVar1 = fVar1 + (1.0 - fVar1) / 10.0 + 0.01;
      *(float *)(((unsigned char *)self) + 0x50) = fVar1;
      if (1.0 < fVar1) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
        *(int *)(((unsigned char *)self) + 0x5c) = *(int *)(((unsigned char *)self) + 0x5c) + 1;
        return 0;
      }
    }
    else {
      fVar1 = fVar1 + (0.0 - fVar1) / 10.0 + -0.01;
      *(float *)(((unsigned char *)self) + 0x50) = fVar1;
      if (fVar1 < 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0;
        *(int *)(((unsigned char *)self) + 0x5c) = *(int *)(((unsigned char *)self) + 0x5c) + 1;
        return 1;
      }
    }
    *(undefined4 *)(((unsigned char *)self) + 0x5c) = 0;
  }
  return 0;
}


static lift_fn_register lift_reg_CMenuBase_basicAction(0x326be0UL, (void *)static_cast<undefined1 (*)(CMenuBase *)>(&CMenuBase_basicAction));
