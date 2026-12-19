#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SystemCharOut @ 0x505914

/* SystemCharOut(int, int, int, int) */

void SystemCharOut(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  ulong *puVar5;
  ushort uVar6;
  ulong *puVar7;
  ulong uVar8;
  ulong uVar9;
  long lVar10;
  byte *pbVar11;
  byte *pbVar12;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_SystemCharData_00bc27f0, 0, 8);
  pbVar11 = (*(unsigned char **)&PTR_SystemCharData_00bc27f0) + (long)param_1 * 6 + 2;
  if (-1 < (int)((uint)*pbVar11 + param_2)) {
    pbVar12 = (*(unsigned char **)&PTR_SystemCharData_00bc27f0) + (long)param_1 * 6 + 3;
    if (-1 < (int)((uint)*pbVar12 + param_3)) {
      puVar5 = (ulong *)xpGetSPADAddress();
      *(undefined4 *)(puVar5 + 1) = 0x64808080;
      *(uint *)((long)puVar5 + 0xc) = param_2 & 0xffffU | param_3 << 0x10;
      *puVar5 = *puVar5 | 3;
      *(uint *)((long)puVar5 + 0x14) = (uint)*pbVar11 | (uint)*pbVar12 << 0x10;
      *(uint *)(puVar5 + 2) = (uint)*(ushort *)(puVar2 + (long)param_1 * 6);
      uVar6 = *(ushort *)((long)(puVar2 + (long)param_1 * 6) + 4);
      if ((short)uVar6 < 0) {
        uVar6 = ((ushort)((uint)(int)(short)uVar6 >> 2) & 0x1fc0 | uVar6 >> 4 & 0xf) + 0x7800;
      }
      else {
        uVar6 = (ushort)((uint)(int)(short)uVar6 >> 4) & 0x3f | 0x7fc0;
      }
      *(ushort *)((long)puVar5 + 0x12) = uVar6;
      puVar3 = (decltype(puVar3))lift_load(&PTR_obi_00bc06b8, 0, 8);
      puVar2 = (decltype(puVar2))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
      uVar9 = puVar5[1];
      uVar8 = *puVar5;
      puVar7 = (ulong *)(*(ulong **)lift_load(&PTR_pPrim_00bc00f0, 0, 8));
      puVar7[2] = puVar5[2];
      puVar7[1] = uVar9;
      *puVar7 = uVar8;
      puVar4 = (decltype(puVar4))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
      lVar10 = ((long)param_4 << 3 | 7U) * 8;
      **(ulong **)puVar2 =
           *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar10 + (long)*(int *)puVar3 * 0xa00) &
           0xfffffffffffffffc | **(ulong **)puVar2 & 3;
      iVar1 = *(int *)puVar3;
      uVar8 = *(ulong *)puVar2;
      *(ulong *)(puVar4 + lVar10 + (long)iVar1 * 0xa00) =
           uVar8 & 0xfffffffffffffffc | *(ulong *)(puVar4 + lVar10 + (long)iVar1 * 0xa00) & 3;
      puVar3 = (decltype(puVar3))lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
      puVar5 = (ulong *)(uVar8 + 0x30);
      *puVar5 = *puVar5 & 0xfffffffffffffffc | 1;
      *(uint *)(uVar8 + 0x38) =
           *(uint *)puVar3 >> 4 & 0x10 | *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8) >> 6 & 0xf |
           0xe1000200;
      *puVar5 = *(ulong *)(puVar4 + lVar10 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc | 1;
      uVar9 = *(ulong *)(puVar4 + lVar10 + (long)iVar1 * 0xa00);
      *(ulong *)puVar2 = uVar8 + 0x40;
      *(ulong *)(puVar4 + lVar10 + (long)iVar1 * 0xa00) =
           (ulong)puVar5 & 0xfffffffffffffffc | uVar9 & 3;
    }
  }
  return;
}


static lift_fn_register lift_reg_SystemCharOut(0x405914UL, (void *)static_cast<void (*)(int, int, int, int)>(&SystemCharOut));
