#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsPush @ 0x3eee98

/* CJoyPad_IsPush(int) */

undefined8 CJoyPad_IsPush(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(*(int **)lift_load(&PTR_s_pInstance_00bbfe18, 0, 8));
  if (param_1 < 0) {
    if (piVar1 == (int *)0x0) {
      return 0;
    }
    if (*piVar1 != 0) {
      return 1;
    }
    if (piVar1[1] != 0) {
      return 1;
    }
    if (piVar1[2] != 0) {
      return 1;
    }
    if (piVar1[3] != 0) {
      return 1;
    }
    if (piVar1[4] != 0) {
      return 1;
    }
    if (piVar1[5] != 0) {
      return 1;
    }
    if (piVar1[6] != 0) {
      return 1;
    }
    if (piVar1[7] != 0) {
      return 1;
    }
    if (piVar1[8] != 0) {
      return 1;
    }
    if (piVar1[9] != 0) {
      return 1;
    }
    if (piVar1[10] != 0) {
      return 1;
    }
    if (piVar1[0xb] != 0) {
      return 1;
    }
    if (piVar1[0xc] != 0) {
      return 1;
    }
    if (piVar1[0xd] != 0) {
      return 1;
    }
    if (piVar1[0xe] != 0) {
      return 1;
    }
  }
  else if (piVar1 == (int *)0x0) {
    return 0;
  }
  if (piVar1[param_1] == 0) {
    return 0;
  }
  return 1;
}


static lift_fn_register lift_reg_CJoyPad_IsPush(0x2eee98UL, (void *)static_cast<undefined8 (*)(int)>(&CJoyPad_IsPush));
