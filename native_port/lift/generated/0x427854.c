#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonCancel @ 0x427854

/* CMenuManager_IsButtonCancel() */

undefined8 CMenuManager_IsButtonCancel(void)

{
  ulong uVar1;
  undefined8 uVar2;
  
  uVar1 = (decltype(uVar1))CCursor_IsBackButton();
  if ((uVar1 & 1) == 0) {
    uVar2 = (decltype(uVar2))CJoyPad_IsCancel();
    return uVar2;
  }
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonCancel(0x327854UL, (void *)static_cast<undefined8 (*)()>(&CMenuManager_IsButtonCancel));
