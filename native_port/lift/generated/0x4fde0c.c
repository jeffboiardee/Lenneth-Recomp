#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetBattleParamater @ 0x4fde0c

/* SetBattleParamater(int, PARTYDATA*, ITEMINITDATA const*, bool) */

void SetBattleParamater(int param_1,PARTYDATA *param_2,ITEMINITDATA *param_3,bool param_4)

{
  bool bVar1;
  long lVar2;
  unsigned char PVar3;
  unsigned char PVar4;
  unsigned char PVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  unsigned char IVar11;
  int iVar12;
  long lVar13;
  ushort uVar14;
  int iVar15;
  unsigned char PVar16;
  int iVar17;
  ulong uVar18;
  byte bVar19;
  uint uVar20;
  int iVar21;
  long lVar22;
  
  lVar22 = (long)param_1 * 0xec + -0xec;
  if (param_4) {
    uVar6 = *(ushort *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd8);
    IVar11 = ((unsigned char *)param_3)[(ulong)uVar6 * 0x20 + -4];
    PVar16 = (unsigned char)0xff;
    ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x4d] = (unsigned char)0xff;
    *(undefined2 *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x4f) = 0xffff;
    if ((ulong)uVar6 != 0) {
      bVar1 = ((byte)IVar11 >> 5 & 1) != 0;
      if (bVar1) {
        ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x4f] = (unsigned char)0x0;
      }
      uVar18 = (ulong)bVar1;
      if (((byte)IVar11 >> 6 & 1) != 0) {
        lVar2 = uVar18 + lVar22;
        uVar18 = (ulong)(bVar1 + 1);
        ((unsigned char *)param_2)[lVar2 + 0x9d] = (unsigned char)0x1;
      }
      if ((char)IVar11 < '\0') {
        ((unsigned char *)param_2)[uVar18 + lVar22 + 0x9d] = (unsigned char)0x2;
      }
      PVar16 = ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x4f];
    }
    PVar3 = ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x51];
    if ((((PVar16 != PVar3) && (PVar4 = ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x4e], PVar4 != PVar3)) &&
        (PVar5 = ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x4d], PVar5 != PVar3)) &&
       (((((unsigned char *)param_2)[(long)param_1 * 0xec + -0x51] = (unsigned char)0x0, PVar16 != (unsigned char)0xff ||
         (PVar16 = PVar4, PVar4 != (unsigned char)0xff)) || (PVar16 = PVar5, PVar5 != (unsigned char)0xff)))
       ) {
      ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x51] = PVar16;
    }
  }
  if (param_1 != 1) goto LAB_004fdf24;
  if ((ulong)*(ushort *)(((unsigned char *)param_2) + 0x14) == 0) {
    PVar16 = ((unsigned char *)param_2)[0x9c];
joined_r0x004fdf00:
    if (((byte)PVar16 >> 2 & 1) != 0) {
      *(undefined4 *)(((unsigned char *)param_2) + 0x96) = 0;
    }
    bVar19 = 1;
  }
  else {
    PVar16 = ((unsigned char *)param_2)[0x9c];
    if (((byte)((unsigned char *)param_3)[(ulong)*(ushort *)(((unsigned char *)param_2) + 0x14) * 0x20 + -7] >> 5 & 1) == 0)
    goto joined_r0x004fdf00;
    if (((byte)PVar16 & 1) == 0) {
      bVar19 = 4;
    }
    else {
      *(undefined4 *)(((unsigned char *)param_2) + 0x96) = 0;
      bVar19 = 4;
    }
  }
  ((unsigned char *)param_2)[0x9c] = (unsigned char)((byte)PVar16 & 0xfa | bVar19);
LAB_004fdf24:
  sVar7 = *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce);
  iVar17 = *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xe8) +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x68] * 200;
  if ((sVar7 == 0x34) || (*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) == 0x34)) {
    iVar17 = (iVar17 * 0xf) / 100 + iVar17;
  }
  if ((sVar7 == 0x35) || (*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) == 0x35)) {
    iVar17 = (iVar17 * 0x1e) / 100 + iVar17;
  }
  iVar21 = *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x40);
  if (89999 < iVar17) {
    iVar17 = 90000;
  }
  *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x3c) = iVar17;
  if (iVar17 < iVar21) {
    *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x40) = iVar17;
  }
  iVar12 = (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x65] * 2;
  iVar15 = iVar12 + *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xe4) +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x61] * 0x1e;
  iVar17 = iVar12 + *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xde) +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x5e] * 3;
  iVar21 = iVar12 + *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xe0) +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x6a] +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x5f] * 3;
  uVar20 = iVar12 + *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xe2) +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x6b] +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -100] * 2 +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -99] +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x62] +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x5c] * 0x1e;
  uVar6 = *(ushort *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd8);
  uVar18 = (ulong)uVar6;
  if (0x270e < iVar15) {
    iVar15 = 9999;
  }
  if (0x270e < (int)uVar20) {
    uVar20 = 9999;
  }
  if (0x270e < iVar21) {
    iVar21 = 9999;
  }
  if (0x270e < iVar17) {
    iVar17 = 9999;
  }
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x38) = (short)iVar15;
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x36) = (short)uVar20;
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x34) = (short)iVar21;
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x32) = (short)iVar17;
  if (uVar18 == 0) {
    iVar15 = 0;
  }
  else {
    iVar15 = (int)*(short *)(((unsigned char *)param_3) + uVar18 * 0x20 + -0x1c);
  }
  PVar16 = ((unsigned char *)param_2)[(long)param_1 * 0xec + -0x50];
  lVar2 = 0xb4;
  if (((byte)PVar16 & 2) != 0) {
    lVar2 = 0xb6;
  }
  iVar15 = iVar15 + *(short *)(((unsigned char *)param_2) + lVar2 + lVar22);
  if (((sVar7 == 0x2f) || (sVar7 == 0x30)) ||
     ((ushort)(*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) - 0x2fU) < 2)) {
    iVar15 = (iVar15 * 0x1e) / 100 + iVar15;
  }
  sVar8 = *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd6);
  lVar22 = (long)sVar8;
  if (31999 < iVar15) {
    iVar15 = 32000;
  }
  *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x30) = iVar15;
  if (lVar22 == 0) {
    iVar15 = 0;
    sVar9 = *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd4);
  }
  else {
    iVar15 = (int)*(short *)(((unsigned char *)param_3) + lVar22 * 0x20 + -0x1c);
    sVar9 = *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd4);
  }
  lVar2 = (long)sVar9;
  if (lVar2 != 0) {
    iVar15 = iVar15 + *(short *)(((unsigned char *)param_3) + lVar2 * 0x20 + -0x1c);
  }
  sVar10 = *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd2);
  lVar13 = (long)sVar10;
  if (lVar13 != 0) {
    iVar15 = iVar15 + *(short *)(((unsigned char *)param_3) + lVar13 * 0x20 + -0x1c);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) != 0) {
    iVar15 = iVar15 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) * 0x20 +
                                -0x1c);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) != 0) {
    iVar15 = iVar15 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) * 0x20 +
                                -0x1c);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) != 0) {
    iVar15 = iVar15 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) * 0x20 +
                                -0x1c);
  }
  iVar15 = iVar15 + (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x5d] * 0x14 +
           (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x60] * 10;
  if ((sVar7 == 0x31) || (*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) == 0x31)) {
    iVar15 = (iVar15 * 0x1e) / 100 + iVar15;
  }
  if (31999 < iVar15) {
    iVar15 = 32000;
  }
  *(int *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x2c) = iVar15;
  if (sVar8 == 0) {
    uVar14 = 0;
  }
  else {
    uVar14 = (ushort)(byte)((unsigned char *)param_3)[lVar22 * 0x20 + -0x17];
  }
  if (sVar9 != 0) {
    uVar14 = uVar14 + (byte)((unsigned char *)param_3)[lVar2 * 0x20 + -0x17];
  }
  if (sVar10 != 0) {
    uVar14 = uVar14 + (byte)((unsigned char *)param_3)[lVar13 * 0x20 + -0x17];
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) != 0) {
    uVar14 = uVar14 + (byte)((unsigned char *)param_3)[(long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) * 0x20
                                    + -0x17];
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) != 0) {
    uVar14 = uVar14 + (byte)((unsigned char *)param_3)[(long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) * 0x20
                                    + -0x17];
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) != 0) {
    uVar14 = uVar14 + (byte)((unsigned char *)param_3)[(long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) * 0x20
                                    + -0x17];
  }
  if (0x270e < uVar14) {
    uVar14 = 9999;
  }
  iVar21 = (int)(short)iVar21;
  *(ushort *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x28) = uVar14;
  if (sVar8 != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + lVar22 * 0x20 + -0x1a);
  }
  if (sVar9 != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + lVar2 * 0x20 + -0x1a);
  }
  if (sVar10 != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + lVar13 * 0x20 + -0x1a);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xd0) * 0x20 +
                                -0x1a);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xce) * 0x20 +
                                -0x1a);
  }
  if ((long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) != 0) {
    iVar21 = iVar21 + *(short *)(((unsigned char *)param_3) + (long)*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) * 0x20 +
                                -0x1a);
  }
  if (0x270e < iVar21) {
    iVar21 = 9999;
  }
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x26) = (short)iVar21;
  if (uVar6 == 0) {
    iVar21 = 0;
  }
  else {
    iVar21 = (int)*(short *)(((unsigned char *)param_3) + uVar18 * 0x20 + -0x1a);
  }
  iVar21 = iVar21 + (short)iVar17;
  if (0x270e < iVar21) {
    iVar21 = 9999;
  }
  iVar17 = (int)((uVar20 + ((uVar20 & 0x8000) >> 0xf)) * 0x10000) >> 0x11;
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x24) = (short)iVar21;
  if ((uVar6 != 0) && (((byte)PVar16 >> 1 & 1) != 0)) {
    iVar17 = *(short *)(((unsigned char *)param_3) + uVar18 * 0x20 + -0x1c) + iVar17;
  }
  iVar17 = (uint)(byte)((unsigned char *)param_2)[(long)param_1 * 0xec + -0x5b] * 5 + iVar17;
  if ((sVar7 == 0x32) || (*(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0xcc) == 0x32)) {
    iVar17 = (iVar17 * 0x1e) / 100 + iVar17;
  }
  if (0x270e < iVar17) {
    iVar17 = 9999;
  }
  *(short *)(((unsigned char *)param_2) + (long)param_1 * 0xec + -0x22) = (short)iVar17;
  return;
}


static lift_fn_register lift_reg_SetBattleParamater(0x3fde0cUL, (void *)static_cast<void (*)(int, PARTYDATA *, ITEMINITDATA *, bool)>(&SetBattleParamater));
