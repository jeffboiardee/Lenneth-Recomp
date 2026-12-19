#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateResetKeep @ 0x9b9c54

undefined8 lift_c_inflateResetKeep(long param_1) LIFT_C_LABEL("inflateResetKeep");
undefined8 lift_c_inflateResetKeep(long param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if ((param_1 == 0) || (puVar3 = *(undefined4 **)(param_1 + 0x38), puVar3 == (undefined4 *)0x0)) {
    return 0xfffffffe;
  }
  *(undefined8 *)(puVar3 + 8) = 0;
  uVar2 = puVar3[2];
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  if (uVar2 != 0) {
    *(ulong *)(param_1 + 0x60) = (ulong)uVar2 & 1;
  }
  puVar1 = (undefined4 *)(puVar3 + 0x154);
  *(undefined4 **)(puVar3 + 0x22) = puVar1;
  *(undefined4 **)(puVar3 + 0x1a) = puVar1;
  *(undefined4 **)(puVar3 + 0x18) = puVar1;
  *puVar3 = 0;
  puVar3[0x6f8] = 1;
  puVar3[1] = 0;
  puVar3[3] = 0;
  puVar3[5] = 0x8000;
  *(undefined8 *)(puVar3 + 10) = 0;
  *(undefined8 *)(puVar3 + 0x12) = 0;
  puVar3[0x14] = 0;
  puVar3[0x6f9] = 0xffffffff;
  return 0;
}

static lift_fn_register lift_reg_lift_c_inflateResetKeep_8b9c54(0x8b9c54UL, (void *)static_cast<undefined8 (*)(long)>(&lift_c_inflateResetKeep));
