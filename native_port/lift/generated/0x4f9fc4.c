#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkAndChangeModuleFile @ 0x4f9fc4

/* CBios_checkAndChangeModuleFile(int) */

void __thiscall CBios_checkAndChangeModuleFile(CBios *self,int param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  if (param_1 < 0x127d) {
    if (param_1 < 0x8c4) {
      uVar2 = 1;
      if (param_1 != 1) {
        if (param_1 != 0x87e) {
          return;
        }
        uVar2 = 4;
      }
    }
    else if (param_1 == 0x8c4) {
      uVar2 = 6;
    }
    else {
      if (param_1 != 0x8f4) {
        return;
      }
      uVar2 = 2;
    }
  }
  else if (param_1 < 0x12bc) {
    if (param_1 == 0x127d) {
      uVar2 = 5;
    }
    else {
      if (param_1 != 0x12ba) {
        return;
      }
      uVar2 = 8;
    }
  }
  else if (param_1 == 0x12bc) {
    uVar2 = 3;
  }
  else {
    if (param_1 != 0x12c6) {
      return;
    }
    uVar2 = 7;
  }
  (*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x18] = 1;
  *(undefined4 *)(puVar1 + 0x1c) = uVar2;
  *(int *)(puVar1 + 0x20) = param_1;
  return;
}


static lift_fn_register lift_reg_CBios_checkAndChangeModuleFile(0x3f9fc4UL, (void *)static_cast<void (*)(CBios *, int)>(&CBios_checkAndChangeModuleFile));
