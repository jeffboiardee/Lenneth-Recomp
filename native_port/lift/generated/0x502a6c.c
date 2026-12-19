#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Ascii8Out @ 0x502a6c

/* Camp_Ascii8Out(windowdata_tag*, char const*, int) */

int Camp_Ascii8Out(windowdata_tag *param_1,char *param_2,int param_3)

{
  int iVar1;
  unsigned char wVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  ulong *puVar14;
  int iVar15;
  ulong *puVar16;
  long lVar17;
  ulong uVar18;
  ulong uVar19;
  long lVar20;
  int iVar21;
  
  wVar2 = ((unsigned char *)param_1)[1];
  puVar14 = (ulong *)xpGetSPADAddress();
  puVar13 = (decltype(puVar13))lift_load(&PTR_FontAscii8Table_00bc4ca0, 0, 8);
  puVar12 = (decltype(puVar12))lift_load(&PTR_WindowSysData_00bc3d28, 0, 8);
  lVar20 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  bVar3 = *(byte *)(lVar20 + 0x170);
  bVar4 = *(byte *)(lVar20 + 0x171);
  bVar5 = *(byte *)(lVar20 + 0x172);
  *puVar14 = *puVar14 | 3;
  *(uint *)(puVar14 + 1) =
       (uint)bVar4 * 0x100 + 0x4000 | bVar3 + 0x40 | (uint)bVar5 * 0x10000 + 0x400000;
  *(undefined1 *)((long)puVar14 + 0xb) = 100;
  puVar11 = (decltype(puVar11))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  puVar10 = (decltype(puVar10))lift_load(&PTR_obi_00bc06b8, 0, 8);
  puVar9 = (decltype(puVar9))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
  puVar8 = (decltype(puVar8))lift_load(&PTR_ASCII_PALETTE_Y_00bbff40, 0, 8);
  uVar6 = *(ushort *)(((unsigned char *)param_1) + 0xe);
  uVar7 = *(ushort *)((long)(puVar12 + (ulong)(byte)((unsigned char *)param_1)[1] * 4) + 2);
  iVar1 = (int)*(short *)(((unsigned char *)param_1) + 0xc) + (int)*(short *)(puVar12 + (ulong)(byte)((unsigned char *)param_1)[1] * 4);
  iVar21 = iVar1;
  while( true ) {
    puVar12 = (decltype(puVar12))lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
    bVar3 = *param_2;
    lVar20 = (((ulong)(byte)wVar2 << 3 | 1) + 5) * 8;
    if (bVar3 == 0) break;
    if (bVar3 == 0xb) {
      if ((param_2[1] == 99) || (param_2[2] == 0x6f)) {
        param_3 = (byte)param_2[3] - 0x1f;
        param_2 = param_2 + 4;
      }
      else {
        param_2 = param_2 + 3;
      }
    }
    else if (bVar3 < 0x20) {
      param_2 = param_2 + 1;
    }
    else {
      lVar17 = (ulong)bVar3 - 0x20;
      if (puVar13[lVar17 * 10] == 0) {
        iVar15 = *(short *)(((unsigned char *)param_1) + 0x10) + 8;
      }
      else {
        *(ushort *)((long)puVar14 + 0x12) = (ushort)param_3 | (ushort)(*(int *)puVar8 << 6);
        *(uint *)((long)puVar14 + 0xc) =
             (uint)*(ushort *)(puVar13 + lVar17 * 10 + 2) + iVar21 & 0xffff |
             ((uint)uVar6 + (uint)uVar7 + (uint)*(ushort *)(puVar13 + lVar17 * 10 + 4)) * 0x10000;
        uVar19 = *puVar14;
        *(undefined2 *)(puVar14 + 2) = *(undefined2 *)(puVar13 + lVar17 * 10 + 7);
        *(uint *)((long)puVar14 + 0x14) =
             (uint)(byte)puVar13[lVar17 * 10] | (uint)(byte)puVar13[lVar17 * 10 + 1] << 0x10;
        puVar16 = (ulong *)(*(ulong **)puVar9);
        uVar18 = puVar14[2];
        puVar16[1] = puVar14[1];
        *puVar16 = uVar19;
        puVar16[2] = uVar18;
        **(ulong **)puVar9 =
             *(ulong *)(puVar11 + lVar20 + (long)*(int *)puVar10 * 0xa00) & 0xfffffffffffffffc |
             **(ulong **)puVar9 & 3;
        iVar15 = *(int *)puVar10;
        uVar18 = *(ulong *)puVar9;
        uVar19 = *(ulong *)(puVar11 + lVar20 + (long)iVar15 * 0xa00);
        *(ulong *)puVar9 = uVar18 + 0x18;
        *(ulong *)(puVar11 + lVar20 + (long)iVar15 * 0xa00) =
             uVar18 & 0xfffffffffffffffc | uVar19 & 3;
        iVar15 = (uint)(byte)puVar13[lVar17 * 10 + 6] + (int)*(short *)(((unsigned char *)param_1) + 0x10) + -2;
      }
      param_2 = param_2 + 1;
      iVar21 = iVar15 + iVar21;
    }
  }
  puVar14 = (ulong *)(*(ulong **)puVar9);
  *puVar14 = *puVar14 & 0xfffffffffffffffc | 1;
  *(uint *)(puVar14 + 1) =
       *(uint *)puVar12 >> 4 & 0x10 | *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8) >> 6 & 0xf | 0xe1000200
  ;
  *puVar14 = *(ulong *)(puVar11 + lVar20 + (long)*(int *)puVar10 * 0xa00) & 0xfffffffffffffffc | 1;
  iVar15 = *(int *)puVar10;
  uVar18 = *(ulong *)(puVar11 + lVar20 + (long)iVar15 * 0xa00);
  *(long *)puVar9 = *(long *)puVar9 + 0x10;
  *(ulong *)(puVar11 + lVar20 + (long)iVar15 * 0xa00) =
       (ulong)puVar14 & 0xfffffffffffffffc | uVar18 & 3;
  return iVar21 - iVar1;
}


static lift_fn_register lift_reg_Camp_Ascii8Out(0x402a6cUL, (void *)static_cast<int (*)(windowdata_tag *, char *, int)>(&Camp_Ascii8Out));
