#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetAnalogPosition @ 0x4ea240

/* xpLibpad_GetAnalogPosition(int, int*, int*, int*, int*) */

undefined8
xpLibpad_GetAnalogPosition__0x4ea240(int param_1,int *param_2,int *param_3,int *param_4,int *param_5)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  bVar6 = (decltype(bVar6))lift_load(&DAT_00c25f50, 0, 8);
  iVar5 = (decltype(iVar5))lift_load(&DAT_00c25f28, 0, 8);
  iVar2 = (decltype(iVar2))lift_load(&DAT_00c25f24, 0, 8);
  if (param_1 != 0) {
    *param_2 = 0;
    *param_3 = 0;
    *param_4 = 0;
    *param_5 = 0;
    return 0;
  }
  iVar4 = -(*(int32_t *)&DAT_00c25f54);
  if (-1 < (*(int32_t *)&DAT_00c25f54)) {
    iVar4 = (decltype(iVar4))lift_load(&DAT_00c25f54, 0, 8);
  }
  uVar8 = 0;
  uVar7 = *(uint *)DAT_00c25f50;
  if ((int)*(uint *)DAT_00c25f50 <= iVar4) {
    if (-(*(int32_t *)&DAT_00c25f54) < 1) {
      uVar8 = uVar7 - (*(int32_t *)&DAT_00c25f54);
    }
    else {
      uVar8 = -(*(int32_t *)&DAT_00c25f54) - uVar7;
    }
  }
  uVar9 = *(uint *)DAT_00c25f64;
  if ((int)uVar8 <= (int)*(uint *)DAT_00c25f64) {
    uVar9 = uVar8;
  }
  if (param_2 != (int *)0x0) {
    uVar8 = -*(uint *)DAT_00c25f64;
    if ((int)uVar8 <= (int)uVar9) {
      uVar8 = uVar9;
    }
    *param_2 = uVar8;
  }
  iVar4 = -(*(int32_t *)&DAT_00c25f58);
  if (-1 < (*(int32_t *)&DAT_00c25f58)) {
    iVar4 = (decltype(iVar4))lift_load(&DAT_00c25f58, 0, 8);
  }
  uVar8 = (uint)bVar6;
  uVar9 = 0;
  if ((int)uVar8 <= iVar4) {
    if (-(*(int32_t *)&DAT_00c25f58) < 1) {
      uVar9 = uVar7 - (*(int32_t *)&DAT_00c25f58);
    }
    else {
      uVar9 = -(*(int32_t *)&DAT_00c25f58) - uVar7;
    }
  }
  uVar1 = *(uint *)DAT_00c25f68;
  if ((int)uVar9 <= (int)*(uint *)DAT_00c25f68) {
    uVar1 = uVar9;
  }
  if (param_3 != (int *)0x0) {
    uVar9 = -*(uint *)DAT_00c25f68;
    if ((int)uVar9 <= (int)uVar1) {
      uVar9 = uVar1;
    }
    *param_3 = uVar9;
  }
  iVar3 = (iVar2 - (*(int32_t *)&DAT_00c25f5c)) + -0x80;
  iVar4 = iVar3;
  if (iVar3 < 0) {
    iVar4 = 0x80 - (iVar2 - (*(int32_t *)&DAT_00c25f5c));
  }
  if (iVar4 < (int)uVar8) {
    uVar9 = 0;
  }
  else if (iVar3 < 1) {
    uVar9 = iVar3 + uVar7;
  }
  else {
    uVar9 = iVar3 - uVar7;
  }
  uVar1 = *(uint *)DAT_00c25f6c;
  if ((int)uVar9 <= (int)*(uint *)DAT_00c25f6c) {
    uVar1 = uVar9;
  }
  if (param_4 != (int *)0x0) {
    uVar9 = -*(uint *)DAT_00c25f6c;
    if ((int)uVar9 <= (int)uVar1) {
      uVar9 = uVar1;
    }
    *param_4 = uVar9;
  }
  iVar4 = (iVar5 - (*(int32_t *)&DAT_00c25f60)) + -0x80;
  iVar2 = iVar4;
  if (iVar4 < 0) {
    iVar2 = 0x80 - (iVar5 - (*(int32_t *)&DAT_00c25f60));
  }
  if (iVar2 < (int)uVar7) {
    uVar8 = 0;
  }
  else if (iVar4 < 1) {
    uVar8 = iVar4 + uVar8;
  }
  else {
    uVar8 = iVar4 - uVar8;
  }
  uVar7 = *(uint *)DAT_00c25f70;
  if ((int)uVar8 <= (int)*(uint *)DAT_00c25f70) {
    uVar7 = uVar8;
  }
  if (param_5 == (int *)0x0) {
    return 1;
  }
  uVar8 = -*(uint *)DAT_00c25f70;
  if ((int)uVar8 <= (int)uVar7) {
    uVar8 = uVar7;
  }
  *param_5 = uVar8;
  return 1;
}


static lift_fn_register lift_reg_xpLibpad_GetAnalogPosition(0x3ea240UL, (void *)static_cast<undefined8 (*)(int, int *, int *, int *, int *)>(&xpLibpad_GetAnalogPosition__0x4ea240));
