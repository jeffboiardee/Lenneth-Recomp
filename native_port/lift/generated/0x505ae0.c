#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SystemItemOut @ 0x505ae0

/* SystemItemOut(int, int, int, int) */

void SystemItemOut(int param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  ulong *puVar9;
  ulong *puVar10;
  char *pcVar11;
  ulong uVar12;
  ulong uVar13;
  byte *pbVar14;
  byte *pbVar15;
  ulong uVar16;
  ulong uVar17;
  ulong uVar18;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_SystemCharData_00bc27f0, 0, 8);
  pbVar14 = (*(unsigned char **)&PTR_SystemCharData_00bc27f0) + (long)param_1 * 6 + 2;
  if (-1 < (int)((uint)*pbVar14 + param_2)) {
    pbVar15 = (*(unsigned char **)&PTR_SystemCharData_00bc27f0) + (long)param_1 * 6 + 3;
    if (-1 < (int)((uint)*pbVar15 + param_3)) {
      puVar9 = (ulong *)xpGetSPADAddress();
      *(undefined4 *)(puVar9 + 1) = 0x2c808080;
      sVar4 = (short)param_2;
      sVar3 = (short)param_3;
      *(short *)((long)puVar9 + 0xe) = sVar3;
      *(short *)((long)puVar9 + 0xc) = sVar4 + 6;
      *puVar9 = *puVar9 | 3;
      bVar1 = *pbVar14;
      *(short *)((long)puVar9 + 0x1c) = sVar4 + 6;
      *(short *)((long)puVar9 + 0x16) = sVar3;
      *(ushort *)((long)puVar9 + 0x14) = (ushort)bVar1 + sVar4;
      pcVar11 = (char *)(puVar5 + (long)param_1 * 6);
      *(ushort *)((long)puVar9 + 0x1e) = (ushort)*pbVar15 + sVar3;
      *(ushort *)((long)puVar9 + 0x24) = (ushort)*pbVar14 + sVar4;
      *(ushort *)((long)puVar9 + 0x26) = (ushort)*pbVar15 + sVar3;
      *(char *)(puVar9 + 2) = *pcVar11;
      *(char *)((long)puVar9 + 0x11) = pcVar11[1];
      *(byte *)(puVar9 + 3) = *pbVar14 + *pcVar11;
      *(char *)((long)puVar9 + 0x19) = pcVar11[1];
      *(char *)(puVar9 + 4) = *pcVar11;
      *(byte *)((long)puVar9 + 0x21) = *pbVar15 + pcVar11[1];
      *(byte *)(puVar9 + 5) = *pbVar14 + *pcVar11;
      puVar8 = (decltype(puVar8))lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
      *(byte *)((long)puVar9 + 0x29) = *pbVar15 + pcVar11[1];
      puVar7 = (decltype(puVar7))lift_load(&PTR_obi_00bc06b8, 0, 8);
      puVar6 = (decltype(puVar6))lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8);
      puVar5 = (decltype(puVar5))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
      *(ushort *)((long)puVar9 + 0x12) =
           (*(ushort *)(pcVar11 + 4) >> 2 & 0x1fc0 | *(ushort *)(pcVar11 + 4) >> 4 & 0xf) + 0x7800;
      uVar13 = *puVar9;
      *(ushort *)((long)puVar9 + 0x1a) =
           (ushort)((*(uint *)puVar8 & 0x200) << 2) | (ushort)(*(uint *)puVar8 >> 4) & 0x10 |
           (ushort)(*(uint *)puVar6 >> 6) & 0xf;
      puVar10 = (ulong *)(*(ulong **)puVar5);
      uVar18 = puVar9[3];
      uVar17 = puVar9[2];
      uVar12 = puVar9[5];
      uVar16 = puVar9[4];
      puVar10[1] = puVar9[1];
      *puVar10 = uVar13;
      puVar10[3] = uVar18;
      puVar10[2] = uVar17;
      puVar10[5] = uVar12;
      puVar10[4] = uVar16;
      puVar6 = (decltype(puVar6))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
      uVar16 = (long)param_4 << 6 | 0x38;
      **(ulong **)puVar5 =
           *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + uVar16 + (long)*(int *)puVar7 * 0xa00) &
           0xfffffffffffffffc | **(ulong **)puVar5 & 3;
      iVar2 = *(int *)puVar7;
      uVar13 = *(ulong *)puVar5;
      uVar12 = *(ulong *)(puVar6 + uVar16 + (long)iVar2 * 0xa00);
      *(ulong *)puVar5 = uVar13 + 0x30;
      *(ulong *)(puVar6 + uVar16 + (long)iVar2 * 0xa00) = uVar13 & 0xfffffffffffffffc | uVar12 & 3;
    }
  }
  return;
}


static lift_fn_register lift_reg_SystemItemOut(0x405ae0UL, (void *)static_cast<void (*)(int, int, int, int)>(&SystemItemOut));
