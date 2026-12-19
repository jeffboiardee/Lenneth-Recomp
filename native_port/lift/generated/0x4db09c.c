#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004db09c @ 0x4db09c

void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4) LIFT_C_LABEL("FUN_004db09c");
void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4)

{
  ulong uVar1;
  undefined8 *puVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  if (param_4 == 0) {
    return;
  }
  if (param_4 != 4) {
    uVar1 = (ulong)param_4;
    puVar2 = (undefined8 *)(param_3 + 0xc);
    do {
      uVar1 = uVar1 - 1;
      *puVar2 = CONCAT44(0.5 / param_2 + lift_f32hi((uint64_t)(*puVar2)) / param_2,
                         0.5 / param_1 + (float)*puVar2 / param_1);
      puVar2 = (undefined8 *)((long)puVar2 + 0x14);
    } while (uVar1 != 0);
    return;
  }
  fVar3 = *(float *)(param_3 + 0x20);
  fVar4 = *(float *)(param_3 + 0xc);
  fVar8 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
  fVar6 = 1.0 / (fVar8 / 480.0);
  if (fVar3 <= fVar4) {
    if ((fVar3 != 0.0) && (fVar3 < fVar4)) {
      fVar3 = fVar6 + fVar3;
      goto LAB_004db144;
    }
  }
  else if (fVar3 != param_1 - fVar6) {
    fVar3 = fVar3 - fVar6;
LAB_004db144:
    *(float *)(param_3 + 0x20) = fVar3;
  }
  fVar5 = *(float *)(param_3 + 0x48);
  if (fVar5 <= fVar4) {
    if ((fVar5 < fVar4) && (fVar5 != 0.0)) {
      fVar5 = fVar6 + fVar5;
      goto LAB_004db17c;
    }
  }
  else if (fVar5 != param_1 - fVar6) {
    fVar5 = fVar5 - fVar6;
LAB_004db17c:
    *(float *)(param_3 + 0x48) = fVar5;
  }
  fVar7 = *(float *)(param_3 + 0x38);
  fVar9 = *(float *)(param_3 + 0x10);
  if (fVar7 <= fVar9) {
    if ((fVar7 != 0.0) && (fVar7 < fVar9)) {
      fVar7 = fVar6 + fVar7;
      goto LAB_004db1c0;
    }
  }
  else if (fVar7 != param_2 - fVar6) {
    fVar7 = fVar7 - fVar6;
LAB_004db1c0:
    *(float *)(param_3 + 0x38) = fVar7;
  }
  fVar11 = *(float *)(param_3 + 0x4c);
  fVar10 = 0.5 / ((param_1 * fVar8) / 480.0);
  fVar8 = 0.5 / ((param_2 * fVar8) / 480.0);
  if (fVar11 <= fVar9) {
    if ((fVar9 <= fVar11) || (fVar11 == 0.0)) goto LAB_004db1f8;
    fVar11 = fVar6 + fVar11;
  }
  else {
    if (fVar11 == param_2 - fVar6) goto LAB_004db1f8;
    fVar11 = fVar11 - fVar6;
  }
  *(float *)(param_3 + 0x4c) = fVar11;
LAB_004db1f8:
  *(float *)(param_3 + 0x20) = fVar10 + fVar3 / param_1;
  *(float *)(param_3 + 0x24) = fVar8 + *(float *)(param_3 + 0x24) / param_2;
  *(float *)(param_3 + 0xc) = fVar10 + fVar4 / param_1;
  *(float *)(param_3 + 0x10) = fVar8 + fVar9 / param_2;
  *(ulong *)(param_3 + 0x34) =
       CONCAT44(fVar8 + fVar7 / param_2,fVar10 + *(float *)(param_3 + 0x34) / param_1);
  *(ulong *)(param_3 + 0x48) = CONCAT44(fVar8 + fVar11 / param_2,fVar10 + fVar5 / param_1);
  return;
}


static lift_fn_register lift_reg_FUN_004db09c(0x3db09cUL, (void *)static_cast<void (*)(float, float, long, uint)>(&FUN_004db09c));
