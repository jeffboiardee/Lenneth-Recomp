#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ExplanationBoxOut @ 0x50543c

/* ExplanationBoxOut(windowdata_tag*) */

void ExplanationBoxOut(windowdata_tag *param_1)

{
  long lVar1;
  DR_TWIN *pDVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  unsigned char wVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  ushort uVar12;
  ushort uVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  long lVar19;
  undefined *puVar20;
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  ulong *puVar25;
  ulong *puVar26;
  ulong uVar27;
  uint uVar28;
  long lVar29;
  ulong uVar30;
  ulong uVar31;
  ulong uVar32;
  ulong uVar33;
  undefined8 local_70;
  long local_68;
  
  lVar19 = tpidr_el0;
  local_68 = *(long *)(lVar19 + 0x28);
  uVar12 = *(ushort *)(((unsigned char *)param_1) + 0x10);
  wVar8 = ((unsigned char *)param_1)[1];
  uVar13 = *(ushort *)(((unsigned char *)param_1) + 0x12);
  iVar18 = (int)(short)uVar12;
  iVar7 = iVar18;
  if (iVar18 < 0) {
    iVar7 = iVar18 + 1;
  }
  uVar28 = iVar7 >> 1;
  if (0xfe < (int)uVar28) {
    uVar28 = 0xff;
  }
  uVar3 = (int)*(short *)(((unsigned char *)param_1) + 0xc) +
          (int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)wVar8 * 4);
  iVar7 = (int)*(short *)(((unsigned char *)param_1) + 0xe) +
          (int)*(short *)((*(unsigned char **)&PTR_WindowSysData_00bc3d28) + (ulong)(byte)wVar8 * 4);
  puVar25 = (ulong *)xpGetSPADAddress();
  puVar20 = (decltype(puVar20))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
  uVar15 = iVar7 * 0x10000;
  uVar5 = uVar3 & 0xffff | iVar7 * 0x10000;
  uVar17 = (uVar3 + iVar18) - 1;
  *(undefined4 *)(puVar25 + 1) = 0x40000000;
  *(uint *)((long)puVar25 + 0xc) = uVar5;
  uVar6 = uVar15 | uVar17 & 0xffff;
  *(uint *)(puVar25 + 2) = uVar6;
  *puVar25 = *puVar25 | 3;
  puVar22 = (decltype(puVar22))lift_load(&PTR_obi_00bc06b8, 0, 8);
  puVar26 = (ulong *)(*(ulong **)puVar20);
  uVar30 = *puVar25;
  uVar27 = puVar25[2];
  puVar26[1] = puVar25[1];
  *puVar26 = uVar30;
  puVar26[2] = uVar27;
  puVar21 = (decltype(puVar21))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  lVar1 = ((ulong)(byte)wVar8 << 6 | 8) + 8;
  iVar4 = iVar7 + (uint)uVar13;
  **(ulong **)puVar20 =
       *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar1 + (long)*(int *)puVar22 * 0xa00) & 0xfffffffffffffffc
       | **(ulong **)puVar20 & 3;
  iVar14 = *(int *)puVar22;
  uVar30 = *(ulong *)puVar20;
  iVar16 = iVar4 * 0x10000;
  uVar27 = *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00);
  uVar17 = iVar16 - 0x10000U | uVar17 & 0xffff;
  *(ulong *)puVar20 = uVar30 + 0x18;
  *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) = uVar30 & 0xfffffffffffffffc | uVar27 & 3;
  *(uint *)((long)puVar25 + 0xc) = uVar6;
  *(uint *)(puVar25 + 2) = uVar17;
  uVar31 = puVar25[1];
  uVar27 = *puVar25;
  *(ulong *)(uVar30 + 0x28) = puVar25[2];
  *(ulong *)(uVar30 + 0x20) = uVar31;
  *(ulong *)(uVar30 + 0x18) = uVar27;
  *(ulong *)(uVar30 + 0x18) =
       *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x18) & 3;
  uVar27 = *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00);
  uVar6 = iVar16 - 0x10000U | uVar3 & 0xffff;
  *(ulong *)puVar20 = uVar30 + 0x30;
  *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) =
       uVar30 + 0x18 & 0xfffffffffffffffc | uVar27 & 3;
  *(uint *)((long)puVar25 + 0xc) = uVar5;
  *(uint *)(puVar25 + 2) = uVar6;
  uVar31 = puVar25[1];
  uVar27 = *puVar25;
  *(ulong *)(uVar30 + 0x40) = puVar25[2];
  *(ulong *)(uVar30 + 0x38) = uVar31;
  *(ulong *)(uVar30 + 0x30) = uVar27;
  *(ulong *)(uVar30 + 0x30) =
       *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x30) & 3;
  uVar27 = *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00);
  *(ulong *)puVar20 = uVar30 + 0x48;
  *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) =
       uVar30 + 0x30 & 0xfffffffffffffffc | uVar27 & 3;
  *(uint *)((long)puVar25 + 0xc) = uVar6;
  *(uint *)(puVar25 + 2) = uVar17;
  uVar31 = puVar25[1];
  uVar27 = *puVar25;
  *(ulong *)(uVar30 + 0x58) = puVar25[2];
  *(ulong *)(uVar30 + 0x50) = uVar31;
  *(ulong *)(uVar30 + 0x48) = uVar27;
  *(ulong *)(uVar30 + 0x48) =
       *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x48) & 3;
  uVar27 = *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00);
  *(ulong *)puVar20 = uVar30 + 0x60;
  *(ulong *)(puVar21 + lVar1 + (long)iVar14 * 0xa00) =
       uVar30 + 0x48 & 0xfffffffffffffffc | uVar27 & 3;
  puVar25 = (ulong *)xpGetSPADAddress();
  *(undefined4 *)(puVar25 + 1) = 0x62303030;
  *(uint *)((long)puVar25 + 0xc) = uVar3 + 8 & 0xffff | iVar4 * 0x10000;
  *(uint *)(puVar25 + 2) = uVar12 | 0x40000;
  *puVar25 = *puVar25 | 3;
  puVar26 = (ulong *)(*(ulong **)puVar20);
  uVar30 = *puVar25;
  uVar27 = puVar25[2];
  puVar26[1] = puVar25[1];
  *puVar26 = uVar30;
  puVar26[2] = uVar27;
  puVar23 = (decltype(puVar23))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  **(ulong **)puVar20 =
       *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar1 + (long)*(int *)puVar22 * 0xa00) & 0xfffffffffffffffc
       | **(ulong **)puVar20 & 3;
  iVar4 = *(int *)puVar22;
  uVar30 = *(ulong *)puVar20;
  uVar5 = uVar3 + iVar18 + 0xfffe;
  *(ulong *)(puVar23 + lVar1 + (long)iVar4 * 0xa00) =
       uVar30 & 0xfffffffffffffffc | *(ulong *)(puVar23 + lVar1 + (long)iVar4 * 0xa00) & 3;
  *(ulong *)puVar20 = uVar30 + 0x18;
  *(uint *)((long)puVar25 + 0xc) = (uVar5 & 0xffff | iVar7 * 0x10000) + 0x40000;
  *(uint *)(puVar25 + 2) = (uint)uVar13 * 0x10000 + -0x3fff6;
  uVar31 = puVar25[1];
  uVar27 = *puVar25;
  pDVar2 = (DR_TWIN *)(uVar30 + 0x30);
  *(ulong *)(uVar30 + 0x28) = puVar25[2];
  *(ulong *)(uVar30 + 0x20) = uVar31;
  *(ulong *)(uVar30 + 0x18) = uVar27;
  *(ulong *)(uVar30 + 0x18) =
       *(ulong *)(puVar23 + lVar1 + (long)iVar4 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x18) & 3;
  uVar27 = *(ulong *)(puVar23 + lVar1 + (long)iVar4 * 0xa00);
  *(DR_TWIN **)puVar20 = pDVar2;
  local_70 = 0;
  *(ulong *)(puVar23 + lVar1 + (long)iVar4 * 0xa00) =
       uVar30 + 0x18 & 0xfffffffffffffffc | uVar27 & 3;
  xpLibgpu_SetTexWindow(pDVar2,(PS1_RECT *)&local_70);
  iVar7 = *(int *)puVar22;
  *(ulong *)(uVar30 + 0x30) =
       *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x30) & 3;
  lVar29 = *(long *)puVar20;
  *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) =
       (ulong)pDVar2 & 0xfffffffffffffffc | *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) & 3;
  *(long *)puVar20 = lVar29 + 0x10;
  puVar25 = (ulong *)xpGetSPADAddress();
  puVar21 = (decltype(puVar21))lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  *(undefined1 *)((long)puVar25 + 0xb) = 0x2c;
  *puVar25 = *puVar25 | 3;
  lVar29 = *(long *)puVar21;
  bVar9 = *(byte *)(lVar29 + 0x171);
  bVar10 = *(byte *)(lVar29 + 0x170);
  bVar11 = *(byte *)(lVar29 + 0x172);
  *(undefined4 *)(puVar25 + 2) = 0x7fc60000;
  *(uint *)((long)puVar25 + 0x14) = uVar15 + 0x10000 | uVar5 & 0xffff;
  *(uint *)((long)puVar25 + 0x1c) = iVar16 - 0x10000U | uVar3 + 1 & 0xffff;
  *(uint *)((long)puVar25 + 0x24) = iVar16 - 0x10000U | uVar5 & 0xffff;
  puVar24 = (decltype(puVar24))lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
  puVar21 = (decltype(puVar21))lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8);
  *(uint *)(puVar25 + 1) =
       bVar10 + 0x40 | (uint)bVar9 * 0x100 + 0x4000 | (uint)bVar11 * 0x10000 + 0x400000 | 0x2c000000
  ;
  *(uint *)((long)puVar25 + 0xc) = uVar15 + 0x10000 | uVar3 + 1 & 0xffff;
  uVar3 = *(uint *)puVar24;
  uVar5 = *(uint *)puVar21;
  *(ushort *)(puVar25 + 4) = uVar13 << 8;
  *(ushort *)(puVar25 + 5) = (ushort)uVar28 & 0xff | uVar13 << 8;
  *(uint *)(puVar25 + 3) = uVar28 & 0xff | (uVar3 >> 4 & 0x10 | uVar5 >> 6 & 0xf) << 0x10;
  puVar26 = (ulong *)(*(ulong **)puVar20);
  uVar27 = *puVar25;
  uVar31 = puVar25[3];
  uVar30 = puVar25[2];
  uVar33 = puVar25[5];
  uVar32 = puVar25[4];
  puVar26[1] = puVar25[1];
  *puVar26 = uVar27;
  puVar26[3] = uVar31;
  puVar26[2] = uVar30;
  puVar26[5] = uVar33;
  puVar26[4] = uVar32;
  **(ulong **)puVar20 =
       *(ulong *)(puVar23 + lVar1 + (long)*(int *)puVar22 * 0xa00) & 0xfffffffffffffffc |
       **(ulong **)puVar20 & 3;
  local_70 = (decltype(local_70))lift_load(&DAT_00a02368, 0, 8);
  iVar7 = *(int *)puVar22;
  uVar30 = *(ulong *)puVar20;
  uVar27 = *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00);
  pDVar2 = (DR_TWIN *)(uVar30 + 0x30);
  *(DR_TWIN **)puVar20 = pDVar2;
  *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) = uVar30 & 0xfffffffffffffffc | uVar27 & 3;
  xpLibgpu_SetTexWindow(pDVar2,(PS1_RECT *)&local_70);
  iVar7 = *(int *)puVar22;
  *(ulong *)(uVar30 + 0x30) =
       *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) & 0xfffffffffffffffc |
       *(ulong *)(uVar30 + 0x30) & 3;
  lVar29 = *(long *)puVar20;
  *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) =
       (ulong)pDVar2 & 0xfffffffffffffffc | *(ulong *)(puVar23 + lVar1 + (long)iVar7 * 0xa00) & 3;
  *(long *)puVar20 = lVar29 + 0x10;
  if (*(long *)(lVar19 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ExplanationBoxOut(0x40543cUL, (void *)static_cast<void (*)(windowdata_tag *)>(&ExplanationBoxOut));
