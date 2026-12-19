#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeSeq @ 0x42fd10

/* CMenuMakerLogo_changeSeq(int) */

void __thiscall CMenuMakerLogo_changeSeq(CMenuMakerLogo *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0xa8) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0xac) = 0;
  if (param_1 == 2) {
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
  }
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_changeSeq(0x32fd10UL, (void *)static_cast<void (*)(CMenuMakerLogo *, int)>(&CMenuMakerLogo_changeSeq));
