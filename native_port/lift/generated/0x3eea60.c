#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsTrig @ 0x3eea60

/* CJoyPad_IsTrig(int) */

bool CJoyPad_IsTrig(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(*(int **)lift_load(&PTR_s_pInstance_00bbfe18, 0, 8));
  if (param_1 < 0) {
    if (*piVar1 == 1) {
      return true;
    }
    if (piVar1[1] == 1) {
      return true;
    }
    if (piVar1[2] == 1) {
      return true;
    }
    if (piVar1[3] == 1) {
      return true;
    }
    if (piVar1[4] == 1) {
      return true;
    }
    if (piVar1[5] == 1) {
      return true;
    }
    if (piVar1[6] == 1) {
      return true;
    }
    if (piVar1[7] == 1) {
      return true;
    }
    if (piVar1[8] == 1) {
      return true;
    }
    if (piVar1[9] == 1) {
      return true;
    }
    if (piVar1[10] == 1) {
      return true;
    }
    if (piVar1[0xb] == 1) {
      return true;
    }
    if (piVar1[0xc] == 1) {
      return true;
    }
    if (piVar1[0xd] == 1) {
      return true;
    }
    if (piVar1[0xe] == 1) {
      return true;
    }
  }
  return piVar1[param_1] == 1;
}


static lift_fn_register lift_reg_CJoyPad_IsTrig(0x2eea60UL, (void *)static_cast<bool (*)(int)>(&CJoyPad_IsTrig));
