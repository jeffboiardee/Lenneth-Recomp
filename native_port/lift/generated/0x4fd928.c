#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetExperienceParty @ 0x4fd928

/* GetExperienceParty(int, int, PARTYDATA*, ITEMINITDATA const*, bool) */

int GetExperienceParty(int param_1,int param_2,PARTYDATA *param_3,ITEMINITDATA *param_4,bool param_5
                      )

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  unsigned char PVar4;
  byte bVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  short sVar9;
  ulong uVar10;
  short *psVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  PARTYDATA *pPVar15;
  short sVar16;
  short sVar17;
  short sVar18;
  int iVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  
  pPVar15 = (PARTYDATA *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xec);
  PVar4 = (*(unsigned char *)pPVar15);
  if ((byte)PVar4 < 99) {
    iVar14 = 0;
    iVar6 = 90000;
    do {
      uVar10 = (ulong)(byte)PVar4;
      iVar12 = *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x20);
      iVar7 = param_2 - iVar12;
      bVar1 = iVar12 <= param_2;
      iVar19 = param_2;
      param_2 = 0;
      if (bVar1) {
        iVar19 = iVar12;
        param_2 = iVar7;
      }
      iVar12 = iVar12 - iVar19;
      *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xdc) =
           iVar19 + *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xdc);
      *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x20) = iVar12;
      if (0 < iVar12) {
        return iVar14;
      }
      (*(unsigned char *)pPVar15) = (unsigned char)((char)PVar4 + 1);
      if ((byte)((char)PVar4 + 1U) < 99) {
        iVar12 = *(int *)((*(unsigned char **)&PTR_LevelUpExpTable_00bc4ad0) + uVar10 * 4) + iVar12;
      }
      else {
        iVar12 = 0;
      }
      bVar5 = (&BYTE_00a01da8)[(long)param_1 * 10];
      *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x20) = iVar12;
      switch(bVar5) {
      case 0:
      case 1:
        sVar18 = 10;
        sVar9 = 1;
        sVar17 = 2;
        psVar11 = (short *)((*(unsigned char **)&PTR_LevelUpHPTable_00bc5bc8) + uVar10 * 10 + -10);
        sVar16 = 6;
        break;
      case 2:
        sVar16 = 10;
        sVar18 = 3;
        lVar8 = uVar10 * 10 + -8;
        goto LAB_004fdb3c;
      case 3:
        sVar9 = 1;
        sVar17 = 2;
        sVar18 = 8;
        psVar11 = (short *)((*(unsigned char **)&PTR_LevelUpHPTable_00bc5bc8) + uVar10 * 10 + -6);
        sVar16 = 4;
        break;
      case 4:
        sVar18 = 10;
        sVar17 = 3;
        sVar16 = 2;
        psVar11 = (short *)((*(unsigned char **)&PTR_LevelUpHPTable_00bc5bc8) + uVar10 * 10 + -4);
        sVar9 = 3;
        break;
      case 5:
        sVar18 = 0xf;
        sVar16 = 1;
        lVar8 = uVar10 * 10 + -2;
LAB_004fdb3c:
        psVar11 = (short *)((*(unsigned char **)&PTR_LevelUpHPTable_00bc5bc8) + lVar8);
        sVar17 = 1;
        sVar9 = 1;
        break;
      default:
        iVar12 = 0;
        sVar16 = 0;
        sVar18 = 0;
        sVar17 = 0;
        sVar9 = 0;
        goto LAB_004fdb44;
      }
      iVar12 = (int)*psVar11;
LAB_004fdb44:
      uVar10 = (decltype(uVar10))Random();
      uVar21 = *(undefined8 *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd0);
      uVar20 = *(undefined8 *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd8);
      iVar19 = (uint)(-((short)uVar20 == 0x13c) & 1) + (uint)(-((short)uVar21 == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar20 >> 0x10) == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar21 >> 0x10) == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar20 >> 0x20) == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar21 >> 0x20) == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar20 >> 0x30) == 0x13c) & 1) +
               (uint)(-((short)((ulong)uVar21 >> 0x30) == 0x13c) & 1);
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -200) == 0x13c) {
        iVar19 = iVar19 + 1;
      }
      iVar7 = *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x40);
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xc6) == 0x13c) {
        iVar19 = iVar19 + 1;
      }
      iVar12 = iVar12 + (int)uVar10 + (int)((uVar10 >> 1 & 0x7fffffff) / 0x23) * -0x46 +
               iVar19 * 300 + 0x1e;
      iVar19 = iVar12 + *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe8);
      if (89999 < iVar12 + *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe8)) {
        iVar19 = iVar6;
      }
      iVar3 = iVar12 + *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x3c);
      if (89999 < iVar12 + *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x3c)) {
        iVar3 = iVar6;
      }
      *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe8) = iVar19;
      *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x3c) = iVar3;
      if (iVar7 != 0) {
        iVar7 = iVar7 + iVar12;
        if (89999 < iVar7) {
          iVar7 = iVar6;
        }
        *(int *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x40) = iVar7;
      }
      uVar10 = (decltype(uVar10))Random();
      sVar16 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe4) +
               (short)uVar10 + (short)((uVar10 & 0xffffffff) / 5) * -((unsigned char *)5) + sVar16;
      if (0x270e < sVar16) {
        sVar16 = 9999;
      }
      *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe4) = sVar16;
      uVar10 = (decltype(uVar10))Random();
      sVar16 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe2) +
               (short)uVar10 + (short)((uVar10 & 0xffffffff) / 5) * -((unsigned char *)5) + sVar18;
      if (0x270e < sVar16) {
        sVar16 = 9999;
      }
      *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe2) = sVar16;
      uVar10 = (decltype(uVar10))Random();
      sVar17 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe0) +
               (short)uVar10 + (short)((uVar10 & 0xffffffff) / 5) * -((unsigned char *)5) + sVar17;
      if (0x270e < sVar17) {
        sVar17 = 9999;
      }
      *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xe0) = sVar17;
      uVar10 = (decltype(uVar10))Random();
      PVar4 = (*(unsigned char *)pPVar15);
      sVar9 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xde) +
              (short)uVar10 + (short)((uVar10 & 0xffffffff) / 5) * -((unsigned char *)5) + sVar9;
      sVar17 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c);
      if (0x270e < sVar9) {
        sVar9 = 9999;
      }
      *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xde) = sVar9;
      sVar17 = sVar17 + (ushort)(byte)PVar4 * 5;
      sVar9 = sVar17 + 0x3c;
      *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar9;
      if (param_5) {
        sVar16 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd8);
        switch(sVar16) {
        case 0x95:
          sVar9 = sVar17 + 0x50;
          *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar9;
          sVar16 = 0x95;
          break;
        case 0x96:
          sVar9 = sVar17 + 0x50;
          *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar9;
          sVar16 = 0x96;
          break;
        case 0x97:
          sVar9 = sVar17 + 0x50;
          *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar9;
          sVar16 = 0x97;
          break;
        case 0x98:
          sVar9 = sVar17 + 0x50;
          sVar16 = 0x98;
          *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar9;
        }
      }
      else {
        sVar16 = *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd8);
      }
      uVar13 = 2;
      if (sVar16 != 0xe7) {
        uVar13 = 1;
      }
      uVar2 = (uint)(sVar16 == 0xe7);
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd6) == 0xe7) {
        uVar2 = uVar13;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd4) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd2) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xd0) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xce) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xcc) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xca) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -200) == 0xe7) {
        uVar2 = uVar2 + 1;
      }
      if (uVar2 != -(uint)(*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xc6) == 0xe7)) {
        sVar9 = sVar9 + 100;
      }
      if ((999 < sVar9) ||
         (uVar2 != -(uint)(*(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0xc6) == 0xe7))) {
        sVar17 = 999;
        if (sVar9 < 1000) {
          sVar17 = sVar9;
        }
        *(short *)(((unsigned char *)param_3) + (long)param_1 * 0xec + -0x1c) = sVar17;
      }
      SetBattleParamater(param_1,param_3,param_4,false);
      PVar4 = (*(unsigned char *)pPVar15);
      iVar14 = iVar14 + 1;
    } while ((byte)PVar4 < 99);
  }
  else {
    iVar14 = 0;
  }
  return iVar14;
}


static lift_fn_register lift_reg_GetExperienceParty(0x3fd928UL, (void *)static_cast<int (*)(int, int, PARTYDATA *, ITEMINITDATA *, bool)>(&GetExperienceParty));
