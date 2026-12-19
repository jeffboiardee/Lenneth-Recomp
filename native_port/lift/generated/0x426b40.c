#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x426b40

/* CMenuBase_Action() */

void __thiscall CMenuBase_Action(CMenuBase *self)

{
  int iVar1;
  float fVar2;
  
  if (((unsigned char *)self)[0x4d] != (unsigned char)0x0) {
    fVar2 = *(float *)(((unsigned char *)self) + 0x50);
    if (((unsigned char *)self)[0x4c] == (unsigned char)0x0) {
      fVar2 = fVar2 + (1.0 - fVar2) / 10.0 + 0.01;
      *(float *)(((unsigned char *)self) + 0x50) = fVar2;
      if (1.0 < fVar2) {
        iVar1 = *(int *)(((unsigned char *)self) + 0x5c);
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
        goto LAB_00426bcc;
      }
    }
    else {
      fVar2 = fVar2 + (0.0 - fVar2) / 10.0 + -0.01;
      *(float *)(((unsigned char *)self) + 0x50) = fVar2;
      if (fVar2 < 0.0) {
        iVar1 = *(int *)(((unsigned char *)self) + 0x5c);
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0;
LAB_00426bcc:
        *(int *)(((unsigned char *)self) + 0x5c) = iVar1 + 1;
        return;
      }
    }
    *(undefined4 *)(((unsigned char *)self) + 0x5c) = 0;
  }
  return;
}


static lift_fn_register lift_reg_CMenuBase_Action(0x326b40UL, (void *)static_cast<void (*)(CMenuBase *)>(&CMenuBase_Action));
