#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_8x4 @ 0x9b279c

void jpeg_idct_8x4(long param_1,undefined8 param_2,undefined8 param_3,long param_4,ulong param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  undefined1 *puVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  undefined1 local_60 [96];
  
  lVar8 = 0;
  lVar5 = *(long *)(param_1 + 0x1b8) + -0x180;
  puVar6 = (undefined1 *)(local_60);
  do {
    iVar1 = *(int *)(puVar6 + -4);
    iVar2 = *(int *)(puVar6 + -0x14);
    iVar3 = *(int *)(puVar6 + -0x1c);
    iVar4 = *(int *)(puVar6 + -0xc);
    lVar9 = (long)iVar1 + (long)iVar2;
    lVar20 = (long)iVar4 + (long)iVar3;
    lVar19 = (lVar9 + lVar20) * 0x25a1;
    lVar18 = ((long)*(int *)(puVar6 + -8) + (long)*(int *)(puVar6 + -0x18)) * 0x1151;
    lVar13 = lVar19 + lVar20 * -0xc7c;
    lVar16 = lVar18 + (long)*(int *)(puVar6 + -0x18) * 0x187e;
    lVar15 = ((long)iVar1 + (long)iVar3) * -0x1ccd;
    lVar11 = lVar15 + lVar13 + (long)iVar3 * 0x300b;
    lVar19 = lVar19 + lVar9 * -0x3ec5;
    lVar14 = ((long)*(int *)(puVar6 + -0x20) + 0x4010 + (long)*(int *)(puVar6 + -0x10)) * 0x2000;
    lVar9 = lVar14 + lVar16;
    lVar17 = ((long)iVar4 + (long)iVar2) * -0x5203;
    lVar20 = *(long *)(param_4 + lVar8);
    lVar18 = lVar18 + (long)*(int *)(puVar6 + -8) * -0x3b21;
    lVar7 = (((long)*(int *)(puVar6 + -0x20) + 0x4010) - (long)*(int *)(puVar6 + -0x10)) * 0x2000;
    lVar12 = lVar17 + lVar19 + (long)iVar2 * 0x6254;
    *(undefined1 *)(lVar20 + (param_5 & 0xffffffff)) =
         *(undefined1 *)(lVar5 + ((ulong)(lVar9 + lVar11) >> 0x12 & 0x3ff));
    lVar20 = lVar20 + (param_5 & 0xffffffff);
    lVar10 = lVar7 + lVar18;
    *(undefined1 *)(lVar20 + 7) = *(undefined1 *)(lVar5 + ((ulong)(lVar9 - lVar11) >> 0x12 & 0x3ff))
    ;
    lVar7 = lVar7 - lVar18;
    lVar9 = lVar17 + lVar13 + (long)iVar4 * 0x41b3;
    *(undefined1 *)(lVar20 + 1) =
         *(undefined1 *)(lVar5 + ((ulong)(lVar10 + lVar12) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 6) =
         *(undefined1 *)(lVar5 + ((ulong)(lVar10 - lVar12) >> 0x12 & 0x3ff));
    lVar8 = lVar8 + 8;
    lVar10 = lVar15 + lVar19 + (long)iVar1 * 0x98e;
    *(undefined1 *)(lVar20 + 2) = *(undefined1 *)(lVar5 + ((ulong)(lVar7 + lVar9) >> 0x12 & 0x3ff));
    lVar14 = lVar14 - lVar16;
    *(undefined1 *)(lVar20 + 5) = *(undefined1 *)(lVar5 + ((ulong)(lVar7 - lVar9) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 3) =
         *(undefined1 *)(lVar5 + ((ulong)(lVar14 + lVar10) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 4) =
         *(undefined1 *)(lVar5 + ((ulong)(lVar14 - lVar10) >> 0x12 & 0x3ff));
    puVar6 = (undefined1 *)(puVar6 + 0x20);
  } while (lVar8 != 0x20);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_8x4(0x8b279cUL, (void *)static_cast<void (*)(long, undefined8, undefined8, long, ulong)>(&jpeg_idct_8x4));
