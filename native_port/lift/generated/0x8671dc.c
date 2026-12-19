#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// etc1_decode_block @ 0x8671dc

void etc1_decode_block(byte *param_1,long param_2)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  long lVar4;
  uint uVar5;
  ulong uVar6;
  int iVar7;
  int iVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  bool bVar13;
  ulong uVar14;
  ulong uVar15;
  uint uVar16;
  ulong uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  int iVar21;
  uint uVar22;
  uint uVar23;
  long lVar24;
  uint uVar25;
  
  bVar9 = *param_1;
  bVar10 = param_1[1];
  bVar11 = param_1[2];
  bVar12 = param_1[3];
  uVar17 = (ulong)param_1[4] << 0x18 | (ulong)param_1[5] << 0x10 | (ulong)param_1[6] << 8 |
           (ulong)param_1[7];
  if ((bVar12 >> 1 & 1) == 0) {
    uVar16 = bVar9 & 0xf;
    uVar18 = bVar10 & 0xf;
    uVar19 = bVar11 & 0xf;
    uVar22 = bVar9 & 0xf0 | (uint)(bVar9 >> 4);
    uVar16 = uVar16 | uVar16 << 4;
    uVar23 = bVar10 & 0xf0 | (uint)(bVar10 >> 4);
    uVar18 = uVar18 | uVar18 << 4;
    uVar25 = bVar11 & 0xf0 | (uint)(bVar11 >> 4);
    uVar19 = uVar19 | uVar19 << 4;
  }
  else {
    uVar22 = bVar9 & 0xf8 | (uint)(bVar9 >> 5);
    uVar23 = (uint)(bVar10 >> 5) | (uint)(bVar10 >> 3) << 3;
    uVar16 = *(int *)(&DAT_00a45ae8 + ((ulong)bVar9 & 7) * 4) + (uint)(bVar9 >> 3);
    uVar18 = *(int *)(&DAT_00a45ae8 + ((ulong)bVar10 & 7) * 4) + (uint)(bVar10 >> 3);
    uVar19 = *(int *)(&DAT_00a45ae8 + ((ulong)bVar11 & 7) * 4) + (uint)(bVar11 >> 3);
    uVar25 = (uint)(bVar11 >> 5) | (uint)(bVar11 >> 3) << 3;
    uVar16 = uVar16 >> 2 & 7 | (uVar16 & 0x1f) << 3;
    uVar18 = uVar18 >> 2 & 7 | (uVar18 & 0x1f) << 3;
    uVar19 = uVar19 >> 2 & 7 | (uVar19 & 0x1f) << 3;
  }
  uVar15 = (ulong)bVar12 & 1;
  bVar13 = (int)uVar15 != 0;
  uVar14 = 0;
  uVar20 = 3;
  if (bVar13) {
    uVar20 = 1;
  }
  iVar21 = 1;
  if (!bVar13) {
    iVar21 = 2;
  }
  do {
    uVar5 = (uint)uVar14 & uVar20;
    uVar6 = (uVar14 >> iVar21) << 2;
    iVar8 = *(int *)(&DAT_00a45a4c +
                    (uVar17 >> ((uVar5 | uVar6) + 0xf & 0x3f) & 2 |
                    uVar17 >> ((ulong)uVar5 | uVar6 & 0x3c) & 1) * 4 + ((ulong)(bVar12 >> 1) & 0x70)
                    );
    pbVar3 = (byte *)(param_2 + (ulong)(((int)(uVar14 >> iVar21) + uVar5 * 4) * 3));
    uVar5 = (uint)uVar14 + 1;
    uVar14 = (ulong)uVar5;
    iVar1 = iVar8 + uVar22;
    iVar7 = iVar1;
    if (0xfe < iVar1) {
      iVar7 = -1;
    }
    iVar2 = iVar8 + uVar23;
    iVar8 = iVar8 + uVar25;
    *pbVar3 = (byte)iVar7 & ((byte)(iVar1 >> 0x1f) ^ 0xff);
    iVar1 = iVar2;
    if (0xfe < iVar2) {
      iVar1 = -1;
    }
    iVar7 = iVar8;
    if (0xfe < iVar8) {
      iVar7 = -1;
    }
    pbVar3[1] = (byte)iVar1 & ((byte)(iVar2 >> 0x1f) ^ 0xff);
    pbVar3[2] = (byte)iVar7 & ((byte)(iVar8 >> 0x1f) ^ 0xff);
  } while (uVar5 != 8);
  lVar24 = uVar15 * 2;
  uVar14 = 0;
  do {
    iVar1 = ((uint)uVar14 >> iVar21) + ((uint)lVar24 ^ 2);
    lVar4 = (uVar14 & uVar20) + lVar24;
    uVar15 = (ulong)(uint)(iVar1 * 4) + lVar4;
    iVar8 = *(int *)(&DAT_00a45a4c +
                    (uVar17 >> (uVar15 + 0xf & 0x3f) & 2 | uVar17 >> (uVar15 & 0x3f) & 1) * 4 +
                    ((ulong)bVar12 & 0x1c) * 4);
    pbVar3 = (byte *)(param_2 + (ulong)(uint)((iVar1 + (int)lVar4 * 4) * 3));
    iVar1 = iVar8 + uVar16;
    iVar7 = iVar1;
    if (0xfe < iVar1) {
      iVar7 = -1;
    }
    iVar2 = iVar8 + uVar18;
    iVar8 = iVar8 + uVar19;
    *pbVar3 = (byte)iVar7 & ((byte)(iVar1 >> 0x1f) ^ 0xff);
    iVar1 = iVar2;
    if (0xfe < iVar2) {
      iVar1 = -1;
    }
    uVar23 = (uint)uVar14 + 1;
    uVar14 = (ulong)uVar23;
    iVar7 = iVar8;
    if (0xfe < iVar8) {
      iVar7 = -1;
    }
    pbVar3[1] = (byte)iVar1 & ((byte)(iVar2 >> 0x1f) ^ 0xff);
    pbVar3[2] = (byte)iVar7 & ((byte)(iVar8 >> 0x1f) ^ 0xff);
  } while (uVar23 != 8);
  return;
}


static lift_fn_register lift_reg_etc1_decode_block(0x7671dcUL, (void *)static_cast<void (*)(byte *, long)>(&etc1_decode_block));
