#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ButtonPushEffect @ 0x505e4c

/* ButtonPushEffect(windowdata_tag*, int, int, int) */

void ButtonPushEffect(windowdata_tag *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  unsigned char wVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  ulong *puVar15;
  ulong uVar16;
  ulong *puVar17;
  ulong uVar18;
  ulong uVar19;
  ulong uVar20;
  
  if (param_4 < 0xc) {
    wVar4 = ((unsigned char *)param_1)[1];
    iVar1 = param_2 + 0x10;
    iVar2 = param_3 + 0x10;
    puVar15 = (ulong *)xpGetSPADAddress();
    puVar13 = (decltype(puVar13))lift_load(&PTR_obi_00bc06b8, 0, 8);
    puVar12 = (decltype(puVar12))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
    uVar3 = param_4;
    if (param_4 < 0) {
      uVar3 = param_4 + 1;
    }
    uVar6 = (iVar2 + param_4 * -2) * 0x10000;
    iVar8 = (param_4 * -8) / 0xc;
    iVar9 = (param_4 * -0x20) / 0xc;
    uVar3 = (iVar2 - (uVar3 >> 1)) * 0x10000;
    *puVar15 = *puVar15 | 3;
    *(undefined4 *)(puVar15 + 1) = 0x50ffffff;
    *(uint *)((long)puVar15 + 0xc) = uVar3 | iVar8 + iVar1 & 0xffffU;
    *(undefined4 *)(puVar15 + 2) = 0x40ff;
    *(uint *)((long)puVar15 + 0x14) = uVar6 | iVar9 + iVar1 & 0xffffU;
    puVar17 = (ulong *)(*(ulong **)puVar12);
    uVar16 = *puVar15;
    uVar18 = puVar15[2];
    puVar17[1] = puVar15[1];
    *puVar17 = uVar16;
    puVar17[2] = uVar18;
    puVar14 = (decltype(puVar14))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
    uVar18 = (ulong)(byte)wVar4 << 6 | 0x38;
    **(ulong **)puVar12 =
         *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + uVar18 + (long)*(int *)puVar13 * 0xa00) &
         0xfffffffffffffffc | **(ulong **)puVar12 & 3;
    iVar5 = *(int *)puVar13;
    iVar7 = (int)((ulong)((long)param_4 * -0x2aaaaaab) >> 0x20);
    iVar10 = (param_4 * -0x28) / 0xc;
    uVar16 = *(ulong *)puVar12;
    uVar19 = *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00);
    iVar11 = (param_4 * -10) / 0xc;
    *(ulong *)puVar12 = uVar16 + 0x18;
    *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) = uVar16 & 0xfffffffffffffffc | uVar19 & 3;
    *(uint *)((long)puVar15 + 0xc) = uVar3 | iVar1 - iVar8 & 0xffffU;
    *(uint *)((long)puVar15 + 0x14) = uVar6 | iVar1 - iVar9 & 0xffffU;
    uVar20 = puVar15[1];
    uVar19 = *puVar15;
    *(ulong *)(uVar16 + 0x28) = puVar15[2];
    *(ulong *)(uVar16 + 0x20) = uVar20;
    *(ulong *)(uVar16 + 0x18) = uVar19;
    uVar3 = ((iVar7 - (iVar7 >> 0x1f)) + iVar2) * 0x10000;
    uVar6 = (iVar8 + iVar2) * 0x10000;
    *(ulong *)(uVar16 + 0x18) =
         *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) & 0xfffffffffffffffc |
         *(ulong *)(uVar16 + 0x18) & 3;
    uVar19 = *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00);
    *(ulong *)puVar12 = uVar16 + 0x30;
    *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) =
         uVar16 + 0x18 & 0xfffffffffffffffc | uVar19 & 3;
    *(uint *)((long)puVar15 + 0xc) = uVar3 | iVar11 + iVar1 & 0xffffU;
    *(uint *)((long)puVar15 + 0x14) = uVar6 | iVar10 + iVar1 & 0xffffU;
    uVar20 = puVar15[1];
    uVar19 = *puVar15;
    *(ulong *)(uVar16 + 0x40) = puVar15[2];
    *(ulong *)(uVar16 + 0x38) = uVar20;
    *(ulong *)(uVar16 + 0x30) = uVar19;
    *(ulong *)(uVar16 + 0x30) =
         *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) & 0xfffffffffffffffc |
         *(ulong *)(uVar16 + 0x30) & 3;
    uVar19 = *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00);
    *(ulong *)puVar12 = uVar16 + 0x48;
    *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) =
         uVar16 + 0x30 & 0xfffffffffffffffc | uVar19 & 3;
    *(uint *)((long)puVar15 + 0xc) = uVar3 | iVar1 - iVar11 & 0xffffU;
    *(uint *)((long)puVar15 + 0x14) = uVar6 | iVar1 - iVar10 & 0xffffU;
    uVar20 = puVar15[1];
    uVar19 = *puVar15;
    *(ulong *)(uVar16 + 0x58) = puVar15[2];
    *(ulong *)(uVar16 + 0x50) = uVar20;
    *(ulong *)(uVar16 + 0x48) = uVar19;
    *(ulong *)(uVar16 + 0x48) =
         *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) & 0xfffffffffffffffc |
         *(ulong *)(uVar16 + 0x48) & 3;
    *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) =
         uVar16 + 0x48 & 0xfffffffffffffffc | *(ulong *)(puVar14 + uVar18 + (long)iVar5 * 0xa00) & 3
    ;
    *(ulong *)puVar12 = uVar16 + 0x60;
  }
  return;
}


static lift_fn_register lift_reg_ButtonPushEffect(0x405e4cUL, (void *)static_cast<void (*)(windowdata_tag *, int, int, int)>(&ButtonPushEffect));
