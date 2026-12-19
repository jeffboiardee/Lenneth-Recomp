#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DecodeLZRun @ 0x4ff468

/* CDecompress_DecodeLZRun(unsigned char const*, unsigned char*, int) */

undefined8 CDecompress_DecodeLZRun(uchar *param_1,uchar *param_2,int param_3)

{
  ushort *puVar1;
  int iVar2;
  byte bVar3;
  ushort uVar4;
  byte *pbVar5;
  ushort *puVar6;
  ulong uVar7;
  uint uVar8;
  ushort *puVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  byte *pbVar14;
  uint uVar15;
  ulong uVar16;
  ulong uVar17;
  
  if (param_3 < 1) {
    return 1;
  }
  puVar1 = (ushort *)(param_2 + param_3);
LAB_004ff4cc:
  pbVar5 = (byte *)(param_1 + 1);
  uVar10 = (uint)*param_1;
  iVar11 = 8;
  pbVar14 = (byte *)(param_1 + 2);
  if ((*param_1 & 1) != 0) goto LAB_004ff49c;
  do {
    uVar17 = (ulong)*pbVar5;
    bVar3 = pbVar5[1] >> 4;
    uVar7 = (ulong)pbVar5[1] & 0xf;
    uVar13 = bVar3 + 3;
    uVar16 = uVar7 << 8 | uVar17;
    uVar15 = (uint)uVar16;
    if (0x11 < uVar13) {
      if (uVar15 < 0x100) {
        uVar17 = (ulong)pbVar5[2];
        uVar15 = uVar15 + 0x13;
        pbVar5 = (byte *)(pbVar14);
      }
      else {
        uVar15 = (int)uVar7 + 3;
      }
      uVar4 = (ushort)uVar17 | (ushort)((int)uVar17 << 8);
      if (((ulong)param_2 & 1) == 0) {
        iVar2 = uVar15 - 1;
        iVar12 = iVar2;
        if (iVar2 < 3) {
          iVar12 = 2;
        }
        uVar13 = (iVar12 - 1U >> 1) + 1;
        if (uVar13 < 0x10) {
          iVar12 = 0;
          puVar6 = (ushort *)param_2;
LAB_004ff634:
          do {
            iVar12 = iVar12 + 2;
            puVar9 = (ushort *)(puVar6 + 1);
            *puVar6 = uVar4;
            puVar6 = (ushort *)(puVar9);
          } while (iVar12 < iVar2);
        }
        else {
          uVar16 = (ulong)uVar13 & 0xfffffff0;
          iVar12 = (int)uVar16 << 1;
          puVar6 = (ushort *)((long)param_2 + uVar16 * 2);
          puVar9 = (ushort *)((long)param_2 + 0x10);
          uVar7 = uVar16;
          do {
            *(ulong *)(puVar9 + -4) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)(puVar9 + -8) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)(puVar9 + 4) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)puVar9 = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            uVar7 = uVar7 - 0x10;
            puVar9 = (ushort *)(puVar9 + 0x10);
          } while (uVar7 != 0);
          if (uVar16 != uVar13) goto LAB_004ff634;
        }
        puVar9 = (ushort *)(puVar6);
        if (uVar15 <= (uVar15 & 0x1ffe)) goto LAB_004ff740;
      }
      else {
        puVar6 = (ushort *)((long)param_2 + 1);
        *param_2 = (byte)uVar17;
        if ((uVar15 & 1) != 0) {
          uVar13 = uVar15;
          if (uVar15 < 4) {
            uVar13 = 3;
          }
          uVar13 = (uVar13 - 2 >> 1) + 1;
          if (uVar13 < 0x10) {
            uVar8 = 1;
          }
          else {
            uVar16 = (ulong)uVar13 & 0xfffffff0;
            puVar6 = (ushort *)(puVar6 + uVar16);
            uVar8 = (uVar13 >> 4) << 5 | 1;
            pbVar14 = (byte *)((long)param_2 + 0x11);
            uVar7 = uVar16;
            do {
              *(ulong *)(pbVar14 + -8) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
              *(ulong *)(pbVar14 + -0x10) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
              *(ulong *)(pbVar14 + 8) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
              *(ulong *)pbVar14 = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
              uVar7 = uVar7 - 0x10;
              pbVar14 = (byte *)(pbVar14 + 0x20);
            } while (uVar7 != 0);
            if (uVar16 == uVar13) goto LAB_004ff740;
          }
          puVar9 = (ushort *)(puVar6);
          do {
            uVar8 = uVar8 + 2;
            puVar6 = (ushort *)(puVar9 + 1);
            *puVar9 = uVar4;
            puVar9 = (ushort *)(puVar6);
          } while ((int)uVar8 < (int)uVar15);
          goto LAB_004ff740;
        }
        iVar2 = uVar15 - 1;
        iVar12 = iVar2;
        if (iVar2 < 4) {
          iVar12 = 3;
        }
        uVar13 = (iVar12 - 2U >> 1) + 1;
        if (uVar13 < 0x10) {
          uVar8 = 1;
LAB_004ff6bc:
          do {
            uVar8 = uVar8 + 2;
            puVar9 = (ushort *)(puVar6 + 1);
            *puVar6 = uVar4;
            puVar6 = (ushort *)(puVar9);
          } while ((int)uVar8 < iVar2);
        }
        else {
          uVar16 = (ulong)uVar13 & 0xfffffff0;
          puVar6 = (ushort *)(puVar6 + uVar16);
          uVar8 = (uVar13 >> 4) << 5 | 1;
          pbVar14 = (byte *)((long)param_2 + 0x11);
          uVar7 = uVar16;
          do {
            *(ulong *)(pbVar14 + -8) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)(pbVar14 + -0x10) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)(pbVar14 + 8) = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            *(ulong *)pbVar14 = CONCAT26(uVar4,CONCAT24(uVar4,CONCAT22(uVar4,uVar4)));
            uVar7 = uVar7 - 0x10;
            pbVar14 = (byte *)(pbVar14 + 0x20);
          } while (uVar7 != 0);
          if (uVar16 != uVar13) goto LAB_004ff6bc;
        }
        puVar9 = (ushort *)(puVar6);
        if ((int)uVar15 <= (int)((uVar15 - 3 & 0xfffffffe) + 3)) goto LAB_004ff740;
      }
      puVar6 = (ushort *)((long)puVar9 + 1);
      *(byte *)puVar9 = (byte)uVar17;
      goto LAB_004ff740;
    }
    if (uVar15 < 0x10) {
      puVar6 = (ushort *)param_2;
      do {
        uVar13 = uVar13 - 1;
        param_2 = (uchar *)((long)puVar6 + 1);
        *(byte *)puVar6 = *(byte *)((long)puVar6 - uVar16);
        puVar6 = (ushort *)param_2;
      } while (uVar13 != 0);
switchD_004ff51c_default:
      puVar6 = (ushort *)param_2;
    }
    else {
      switch(bVar3) {
      case 0:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 3);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        break;
      case 1:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 4);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        break;
      case 2:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 5);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        break;
      case 3:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 6);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        break;
      case 4:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 7);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        break;
      case 5:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 8);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        break;
      case 6:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 9);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        break;
      case 7:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 10);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        break;
      case 8:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0xb);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        break;
      case 9:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0xc);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        break;
      case 10:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0xd);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        *(byte *)((long)param_2 + 0xc) = pbVar14[0xc];
        break;
      case 0xb:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0xe);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        *(byte *)((long)param_2 + 0xc) = pbVar14[0xc];
        *(byte *)((long)param_2 + 0xd) = pbVar14[0xd];
        break;
      case 0xc:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0xf);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        *(byte *)((long)param_2 + 0xc) = pbVar14[0xc];
        *(byte *)((long)param_2 + 0xd) = pbVar14[0xd];
        *(byte *)((long)param_2 + 0xe) = pbVar14[0xe];
        break;
      case 0xd:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0x10);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        *(byte *)((long)param_2 + 0xc) = pbVar14[0xc];
        *(byte *)((long)param_2 + 0xd) = pbVar14[0xd];
        *(byte *)((long)param_2 + 0xe) = pbVar14[0xe];
        *(byte *)((long)param_2 + 0xf) = pbVar14[0xf];
        break;
      case 0xe:
        pbVar14 = (byte *)((long)param_2 - uVar16);
        puVar6 = (ushort *)((long)param_2 + 0x11);
        *param_2 = *pbVar14;
        *(byte *)((long)param_2 + 1) = pbVar14[1];
        *(byte *)((long)param_2 + 2) = pbVar14[2];
        *(byte *)((long)param_2 + 3) = pbVar14[3];
        *(byte *)((long)param_2 + 4) = pbVar14[4];
        *(byte *)((long)param_2 + 5) = pbVar14[5];
        *(byte *)((long)param_2 + 6) = pbVar14[6];
        *(byte *)((long)param_2 + 7) = pbVar14[7];
        *(byte *)((long)param_2 + 8) = pbVar14[8];
        *(byte *)((long)param_2 + 9) = pbVar14[9];
        *(byte *)((long)param_2 + 10) = pbVar14[10];
        *(byte *)((long)param_2 + 0xb) = pbVar14[0xb];
        *(byte *)((long)param_2 + 0xc) = pbVar14[0xc];
        *(byte *)((long)param_2 + 0xd) = pbVar14[0xd];
        *(byte *)((long)param_2 + 0xe) = pbVar14[0xe];
        *(byte *)((long)param_2 + 0xf) = pbVar14[0xf];
        *(byte *)((long)param_2 + 0x10) = pbVar14[0x10];
        break;
      default:
        goto switchD_004ff51c_default;
      }
    }
LAB_004ff740:
    pbVar5 = (byte *)(pbVar5 + 2);
    param_2 = (uchar *)puVar6;
    while( true ) {
      if ((void *)puVar1 <= param_2) {
        return 1;
      }
      iVar11 = iVar11 + -1;
      param_1 = pbVar5;
      if (iVar11 == 0) goto LAB_004ff4cc;
      uVar10 = (int)uVar10 >> 1;
      pbVar14 = (byte *)(pbVar5 + 1);
      if ((uVar10 & 1) == 0) break;
LAB_004ff49c:
      *param_2 = *pbVar5;
      pbVar5 = (byte *)(pbVar14);
      param_2 = (uchar *)((long)param_2 + 1);
    }
  } while( true );
}


static lift_fn_register lift_reg_CDecompress_DecodeLZRun(0x3ff468UL, (void *)static_cast<undefined8 (*)(uchar *, uchar *, int)>(&CDecompress_DecodeLZRun));
