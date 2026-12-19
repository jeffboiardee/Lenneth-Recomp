#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x42fb68

/* CMenuMakerLogo_Action() */

void __thiscall CMenuMakerLogo_Action(CMenuMakerLogo *self)

{
  ulong uVar1;
  int iVar2;
  
  uVar1 = (decltype(uVar1))CMenuBase_basicAction((CMenuBase *)self);
  if (((((uVar1 & 1) != 0) && (*(float *)(((unsigned char *)self) + 0x50) <= 0.0)) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) &&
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
  iVar2 = *(int *)(((unsigned char *)self) + 0xac);
  if (iVar2 == 300) {
    if (*(int *)(((unsigned char *)self) + 0xa8) == 1) {
      *(undefined8 *)(((unsigned char *)self) + 0xa8) = lift_load(&DAT_009ddb30, 0, 8);
      if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
      }
      iVar2 = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    }
    else if (*(int *)(((unsigned char *)self) + 0xa8) == 0) {
      *(undefined8 *)(((unsigned char *)self) + 0xa8) = lift_load(&DAT_009c93c8, 0, 8);
      iVar2 = 0;
    }
    else {
      iVar2 = 300;
    }
  }
  *(int *)(((unsigned char *)self) + 0xac) = iVar2 + 1;
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_Action(0x32fb68UL, (void *)static_cast<void (*)(CMenuMakerLogo *)>(&CMenuMakerLogo_Action));
