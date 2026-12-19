#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0086955c @ 0x86955c

void FUN_0086955c(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4,
                 int param_5,uint param_6,uint param_7,int *param_8) LIFT_C_LABEL("FUN_0086955c");
void FUN_0086955c(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4,
                 int param_5,uint param_6,uint param_7,int *param_8)

{
  long lVar1;
  bool bVar2;
  uint uVar3;
  long lVar4;
  uint uVar5;
  int iVar6;
  int iVar8;
  int iVar9;
  undefined8 uVar7;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  
  lVar1 = tpidr_el0;
  bVar2 = param_5 == 0;
  uVar3 = 7;
  if (bVar2) {
    uVar3 = 3;
  }
  lVar4 = *(long *)(lVar1 + 0x28);
  uVar5 = 8;
  if (bVar2) {
    uVar5 = 4;
  }
  iVar6 = (int)*param_1;
  iVar11 = (int)((ulong)*param_1 >> 0x20);
  iVar9 = -4;
  if (bVar2) {
    iVar9 = -2;
  }
  iVar9 = ((uVar5 & param_6 << 1 | uVar3 & param_6) ^ uVar5) + iVar9;
  iVar6 = ((int)*param_2 - iVar6) * iVar9 + iVar6 * uVar5;
  iVar8 = ((int)((ulong)*param_2 >> 0x20) - iVar11) * iVar9 + iVar11 * uVar5;
  iVar10 = (int)*param_3;
  iVar12 = (int)((ulong)*param_3 >> 0x20);
  iVar11 = ((param_7 & 3 | (param_7 >> 1 & 1) << 2) ^ 4) - 2;
  iVar10 = iVar6 * 4 + ((iVar10 * uVar5 - iVar6) + ((int)*param_4 - iVar10) * iVar9) * iVar11;
  iVar12 = iVar8 * 4 +
           ((iVar12 * uVar5 - iVar8) + ((int)((ulong)*param_4 >> 0x20) - iVar12) * iVar9) * iVar11;
  iVar6 = (int)param_1[1];
  iVar8 = (int)((ulong)param_1[1] >> 0x20);
  iVar6 = ((int)param_2[1] - iVar6) * iVar9 + iVar6 * uVar5;
  iVar8 = ((int)((ulong)param_2[1] >> 0x20) - iVar8) * iVar9 + iVar8 * uVar5;
  iVar13 = (int)param_3[1];
  iVar14 = (int)((ulong)param_3[1] >> 0x20);
  iVar6 = iVar6 * 4 + ((iVar13 * uVar5 - iVar6) + ((int)param_4[1] - iVar13) * iVar9) * iVar11;
  iVar9 = iVar8 * 4 +
          ((iVar14 * uVar5 - iVar8) + ((int)((ulong)param_4[1] >> 0x20) - iVar14) * iVar9) * iVar11;
  uVar7 = (decltype(uVar7))CONCAT44(iVar9,iVar6);
  *(ulong *)param_8 = CONCAT44(iVar12,iVar10);
  *(undefined8 *)(param_8 + 2) = uVar7;
  if (param_5 == 0) {
    iVar10 = iVar10 >> 1;
    iVar12 = iVar12 >> 1;
    iVar6 = iVar6 >> 1;
    *(ulong *)param_8 = CONCAT44(iVar12,iVar10);
    param_8[2] = iVar6;
  }
  else {
    iVar10 = iVar10 >> 2;
    iVar12 = iVar12 >> 2;
    uVar7 = (decltype(uVar7))NEON_sshl(uVar7,CONCAT44(-(int)(*(ulong *)DAT_009c73e8 >> 0x20),-*(int *)DAT_009c73e8),4);
    iVar9 = (int)((ulong)uVar7 >> 0x20);
    iVar6 = (int)uVar7;
    *(ulong *)param_8 = CONCAT44(iVar12,iVar10);
    *(undefined8 *)(param_8 + 2) = uVar7;
  }
  *param_8 = iVar10 + (iVar10 >> 5);
  param_8[1] = iVar12 + (iVar12 >> 5);
  param_8[2] = iVar6 + (iVar6 >> 5);
  param_8[3] = iVar9 + (iVar9 >> 4);
  if (*(long *)(lVar1 + 0x28) != lVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_0086955c(0x76955cUL, (void *)static_cast<void (*)(undefined8 *, undefined8 *, undefined8 *, undefined8 *, int, uint, uint, int *)>(&FUN_0086955c));
