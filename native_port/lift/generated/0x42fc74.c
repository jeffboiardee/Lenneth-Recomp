#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// control @ 0x42fc74

/* CMenuMakerLogo_control() */

void __thiscall CMenuMakerLogo_control(CMenuMakerLogo *self)

{
  ulong uVar1;
  
  if (((*(float *)(((unsigned char *)self) + 0x50) <= 0.0) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) &&
     (uVar1 = (decltype(uVar1))CMenuBase_IsActiveWindow((CMenuBase *)self,-1), (uVar1 & 1) != 0)) {
    if (*(int *)(((unsigned char *)self) + 0xa8) == 1) {
      uVar1 = (decltype(uVar1))CMenuManager_IsButtonAny();
      if ((uVar1 & 1) != 0) {
        *(undefined8 *)(((unsigned char *)self) + 0xa8) = lift_load(&DAT_009ddb30, 0, 8);
        if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
          *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
      }
    }
    else if ((*(int *)(((unsigned char *)self) + 0xa8) == 0) && (uVar1 = (decltype(uVar1))CMenuManager_IsButtonAny(), (uVar1 & 1) != 0)
            ) {
      *(undefined8 *)(((unsigned char *)self) + 0xa8) = lift_load(&DAT_009c93c8, 0, 8);
    }
  }
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_control(0x32fc74UL, (void *)static_cast<void (*)(CMenuMakerLogo *)>(&CMenuMakerLogo_control));
