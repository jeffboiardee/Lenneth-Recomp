#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsScenarioSkipButton @ 0x427e9c

/* CMenuManager_IsScenarioSkipButton(int) */

bool __thiscall CMenuManager_IsScenarioSkipButton(CMenuManager *self,int param_1)

{
  ulong uVar1;
  
  if (((unsigned char *)self)[0x34] == (unsigned char)0x0) {
    return param_1 != 0;
  }
  if ((*(long *)(((unsigned char *)self) + 0x10) == 0) ||
     ((((uVar1 = (decltype(uVar1))CJoyPad_IsDecision(), (uVar1 & 1) == 0 &&
        (uVar1 = (decltype(uVar1))CCursor_IsBackButton(), (uVar1 & 1) == 0)) &&
       (uVar1 = (decltype(uVar1))CJoyPad_IsCancel(), (uVar1 & 1) == 0)) &&
      ((uVar1 = (decltype(uVar1))CCursor_IsTrig(-1), (uVar1 & 1) == 0 &&
       (uVar1 = (decltype(uVar1))CJoyPad_IsTrig(5), (uVar1 & 1) == 0)))))) {
    return false;
  }
  return true;
}


static lift_fn_register lift_reg_CMenuManager_IsScenarioSkipButton(0x327e9cUL, (void *)static_cast<bool (*)(CMenuManager *, int)>(&CMenuManager_IsScenarioSkipButton));
