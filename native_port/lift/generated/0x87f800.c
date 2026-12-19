#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0087f800 @ 0x87f800

void FUN_0087f800(undefined8 param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_0087f800");
void FUN_0087f800(undefined8 param_1,undefined8 *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)param_2[0xc];
  if (pvVar1 != (void *)0x0) {
    param_2[0xd] = (uint64_t)(uintptr_t)pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = (void *)param_2[9];
  if (pvVar1 != (void *)0x0) {
    param_2[10] = (uint64_t)(uintptr_t)pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = (void *)param_2[6];
  if (pvVar1 != (void *)0x0) {
    param_2[7] = (uint64_t)(uintptr_t)pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = (void *)param_2[3];
  if (pvVar1 != (void *)0x0) {
    param_2[4] = (uint64_t)(uintptr_t)pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = (void *)*param_2;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  param_2[1] = (uint64_t)(uintptr_t)pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_FUN_0087f800(0x77f800UL, (void *)static_cast<void (*)(undefined8, undefined8 *)>(&FUN_0087f800));
