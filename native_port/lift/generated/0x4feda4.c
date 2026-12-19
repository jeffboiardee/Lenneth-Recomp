#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DecodeLZOnly @ 0x4feda4

/* CDecompress_DecodeLZOnly(unsigned char const*, unsigned char*) */

undefined8 CDecompress_DecodeLZOnly(uchar *param_1,uchar *param_2)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  ulong uVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  
LAB_004feddc:
  pbVar2 = (byte *)(param_1 + 1);
  bVar1 = *param_1;
  uVar3 = (uint)bVar1;
  iVar4 = 8;
  param_1 = pbVar2;
  if ((bVar1 & 1) != 0) goto LAB_004fedc0;
  do {
    uVar5 = ((ulong)param_1[1] & 0xf) << 8 | (ulong)*param_1;
    if ((uint)uVar5 == 0) {
      return 1;
    }
    bVar1 = param_1[1] >> 4;
    if ((uint)uVar5 < 0x10) {
      iVar6 = bVar1 + 3;
      do {
        iVar6 = iVar6 + -1;
        pbVar2 = (byte *)(param_2 + 1);
        *param_2 = param_2[-uVar5];
        param_2 = pbVar2;
      } while (iVar6 != 0);
    }
    else {
      switch(bVar1) {
      case 0:
        lVar7 = 2;
        lVar8 = 1;
        lVar9 = 1;
        lVar10 = 2;
        *param_2 = param_2[-uVar5];
        lVar11 = 3;
        break;
      case 1:
        lVar7 = 3;
        lVar10 = 3;
        *param_2 = param_2[-uVar5];
        lVar8 = 2;
        lVar9 = 2;
        param_2[1] = (param_2 + -uVar5)[1];
        lVar11 = 4;
        break;
      case 2:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 4;
        *param_2 = *pbVar2;
        lVar7 = 4;
        param_2[1] = pbVar2[1];
        lVar8 = 3;
        lVar9 = 3;
        param_2[2] = pbVar2[2];
        lVar11 = 5;
        break;
      case 3:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 5;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        lVar7 = 5;
        param_2[2] = pbVar2[2];
        lVar8 = 4;
        lVar9 = 4;
        param_2[3] = pbVar2[3];
        lVar11 = 6;
        break;
      case 4:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 6;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        lVar7 = 6;
        param_2[3] = pbVar2[3];
        lVar8 = 5;
        lVar9 = 5;
        param_2[4] = pbVar2[4];
        lVar11 = 7;
        break;
      case 5:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 7;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        lVar7 = 7;
        param_2[4] = pbVar2[4];
        lVar8 = 6;
        lVar9 = 6;
        param_2[5] = pbVar2[5];
        lVar11 = 8;
        break;
      case 6:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 8;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        lVar7 = 8;
        param_2[5] = pbVar2[5];
        lVar8 = 7;
        lVar9 = 7;
        param_2[6] = pbVar2[6];
        lVar11 = 9;
        break;
      case 7:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 9;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        lVar7 = 9;
        param_2[6] = pbVar2[6];
        lVar8 = 8;
        lVar9 = 8;
        param_2[7] = pbVar2[7];
        lVar11 = 10;
        break;
      case 8:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 10;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        lVar7 = 10;
        param_2[7] = pbVar2[7];
        lVar8 = 9;
        lVar9 = 9;
        param_2[8] = pbVar2[8];
        lVar11 = 0xb;
        break;
      case 9:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0xb;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        lVar7 = 0xb;
        param_2[8] = pbVar2[8];
        lVar8 = 10;
        lVar9 = 10;
        param_2[9] = pbVar2[9];
        lVar11 = 0xc;
        break;
      case 10:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0xc;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        lVar7 = 0xc;
        param_2[9] = pbVar2[9];
        lVar8 = 0xb;
        lVar9 = 0xb;
        param_2[10] = pbVar2[10];
        lVar11 = 0xd;
        break;
      case 0xb:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0xd;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        param_2[9] = pbVar2[9];
        lVar7 = 0xd;
        param_2[10] = pbVar2[10];
        lVar8 = 0xc;
        lVar9 = 0xc;
        param_2[0xb] = pbVar2[0xb];
        lVar11 = 0xe;
        break;
      case 0xc:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0xe;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        param_2[9] = pbVar2[9];
        param_2[10] = pbVar2[10];
        lVar7 = 0xe;
        param_2[0xb] = pbVar2[0xb];
        lVar8 = 0xd;
        lVar9 = 0xd;
        param_2[0xc] = pbVar2[0xc];
        lVar11 = 0xf;
        break;
      case 0xd:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0xf;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        param_2[9] = pbVar2[9];
        param_2[10] = pbVar2[10];
        param_2[0xb] = pbVar2[0xb];
        lVar7 = 0xf;
        param_2[0xc] = pbVar2[0xc];
        lVar8 = 0xe;
        lVar9 = 0xe;
        param_2[0xd] = pbVar2[0xd];
        lVar11 = 0x10;
        break;
      case 0xe:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0x10;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        param_2[9] = pbVar2[9];
        param_2[10] = pbVar2[10];
        param_2[0xb] = pbVar2[0xb];
        param_2[0xc] = pbVar2[0xc];
        lVar7 = 0x10;
        param_2[0xd] = pbVar2[0xd];
        lVar8 = 0xf;
        lVar9 = 0xf;
        param_2[0xe] = pbVar2[0xe];
        lVar11 = 0x11;
        break;
      case 0xf:
        pbVar2 = (byte *)(param_2 + -uVar5);
        lVar10 = 0x11;
        *param_2 = *pbVar2;
        param_2[1] = pbVar2[1];
        param_2[2] = pbVar2[2];
        param_2[3] = pbVar2[3];
        param_2[4] = pbVar2[4];
        param_2[5] = pbVar2[5];
        param_2[6] = pbVar2[6];
        param_2[7] = pbVar2[7];
        param_2[8] = pbVar2[8];
        param_2[9] = pbVar2[9];
        param_2[10] = pbVar2[10];
        param_2[0xb] = pbVar2[0xb];
        param_2[0xc] = pbVar2[0xc];
        param_2[0xd] = pbVar2[0xd];
        lVar7 = 0x11;
        param_2[0xe] = pbVar2[0xe];
        lVar8 = 0x10;
        lVar9 = 0x10;
        param_2[0xf] = pbVar2[0xf];
        lVar11 = 0x12;
      }
      param_2[lVar9] = param_2[lVar8 - uVar5];
      param_2[lVar10] = param_2[lVar7 - uVar5];
      pbVar2 = (byte *)(param_2 + lVar11);
    }
    param_1 = param_1 + 2;
    param_2 = pbVar2;
    while( true ) {
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) goto LAB_004feddc;
      uVar3 = (int)uVar3 >> 1;
      if ((uVar3 & 1) == 0) break;
LAB_004fedc0:
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
  } while( true );
}


static lift_fn_register lift_reg_CDecompress_DecodeLZOnly(0x3feda4UL, (void *)static_cast<undefined8 (*)(uchar *, uchar *)>(&CDecompress_DecodeLZOnly));
