#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonAny @ 0x4278a0

/* CMenuManager_IsButtonAny() */

undefined8 CMenuManager_IsButtonAny(void)

{
  ulong uVar1;
  undefined8 uVar2;
  
  uVar1 = (decltype(uVar1))CJoyPad_IsDecision();
  if (((((uVar1 & 1) == 0) && (uVar1 = (decltype(uVar1))CCursor_IsBackButton(), (uVar1 & 1) == 0)) &&
      (uVar1 = (decltype(uVar1))CJoyPad_IsCancel(), (uVar1 & 1) == 0)) &&
     (uVar1 = (decltype(uVar1))CCursor_IsTrig(-1), (uVar1 & 1) == 0)) {
    uVar2 = (decltype(uVar2))CJoyPad_IsTrig(5);
    return uVar2;
  }
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonAny(0x3278a0UL, (void *)static_cast<undefined8 (*)()>(&CMenuManager_IsButtonAny));
