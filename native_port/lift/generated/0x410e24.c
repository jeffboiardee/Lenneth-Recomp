#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MultiplyMatrix @ 0x410e24

/* ss_MultiplyMatrix(float const*, float const*, float*) */

void ss_MultiplyMatrix(float *param_1,float *param_2,float *param_3)

{
  uint uVar1;
  long lVar2;
  uint uVar3;
  ulong uVar4;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  long local_18;
  
  lVar2 = tpidr_el0;
  local_18 = *(long *)(lVar2 + 0x28);
  uVar4 = 0;
  do {
    uVar3 = (uint)uVar4;
    uVar1 = uVar3 & 0x7ffffffc;
    *(float *)((long)&local_58 + uVar4 * 4) =
         param_1[uVar1] * param_2[uVar3 & 3] + param_1[uVar1 | 1] * param_2[uVar3 & 3 | 4] +
         param_1[uVar1 | 2] * param_2[uVar3 & 3 | 8] +
         *(float *)((long)param_1 + (((uVar4 & 0xfffffffc) >> 2) << 4 | 0xc)) *
         param_2[uVar3 & 3 | 0xc];
    uVar4 = uVar4 + 1;
  } while (uVar4 != 0x10);
  *(undefined8 *)(param_3 + 10) = uStack_30;
  *(undefined8 *)(param_3 + 8) = local_38;
  *(undefined8 *)(param_3 + 0xe) = uStack_20;
  *(undefined8 *)(param_3 + 0xc) = local_28;
  *(undefined8 *)(param_3 + 2) = uStack_50;
  *(undefined8 *)param_3 = local_58;
  *(undefined8 *)(param_3 + 6) = uStack_40;
  *(undefined8 *)(param_3 + 4) = local_48;
  if (*(long *)(lVar2 + 0x28) != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_MultiplyMatrix(0x310e24UL, (void *)static_cast<void (*)(float *, float *, float *)>(&ss_MultiplyMatrix));
