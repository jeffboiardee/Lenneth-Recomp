#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x42cc90

/* CMenuOption_Action() */

void __thiscall CMenuOption_Action(CMenuOption *self)

{
  ulong uVar1;
  
  uVar1 = (decltype(uVar1))CMenuBase_basicAction((CMenuBase *)self);
  if ((((uVar1 & 1) != 0) && (*(float *)(((unsigned char *)self) + 0x50) <= 0.0)) && (2 < *(int *)(((unsigned char *)self) + 0x5c))) {
    CMenuBase_IsActiveWindow((CMenuBase *)self,-1);
  }
  if (((unsigned char *)self)[0x4c] == (unsigned char)0x0) {
    return;
  }
  CMenuOption_update(self);
  return;
}


static lift_fn_register lift_reg_CMenuOption_Action(0x32cc90UL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_Action));
