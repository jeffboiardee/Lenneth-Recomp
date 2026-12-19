#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_6x3 @ 0x9b2e5c

void jpeg_idct_6x3(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  short sVar21;
  short sVar22;
  short sVar23;
  short sVar24;
  short sVar25;
  short sVar26;
  short sVar27;
  short sVar28;
  short sVar29;
  short sVar30;
  short sVar31;
  short sVar32;
  long lVar33;
  long lVar34;
  long lVar35;
  long lVar36;
  long lVar37;
  long lVar38;
  int *piVar39;
  long lVar40;
  long lVar41;
  long lVar42;
  long lVar43;
  long lVar44;
  long lVar45;
  long lVar46;
  long lVar47;
  long lVar48;
  long lVar49;
  
  param_5 = param_5 & 0xffffffff;
  piVar39 = (int *)(*(int **)(param_2 + 0x58));
  sVar21 = param_3[10];
  iVar9 = piVar39[0x12];
  iVar10 = piVar39[0x10];
  iVar11 = piVar39[8];
  iVar12 = piVar39[0x11];
  iVar13 = piVar39[9];
  sVar22 = param_3[0x10];
  lVar38 = *(long *)(param_1 + 0x1b8) + -0x180;
  sVar23 = param_3[8];
  sVar24 = param_3[0x11];
  sVar25 = param_3[9];
  sVar26 = param_3[0x12];
  iVar14 = piVar39[10];
  sVar27 = param_3[0x13];
  iVar15 = piVar39[0x13];
  sVar28 = param_3[0xb];
  iVar16 = piVar39[0xb];
  iVar17 = piVar39[0x14];
  iVar18 = piVar39[0xc];
  iVar19 = piVar39[0x15];
  sVar29 = param_3[0x14];
  sVar30 = param_3[0xc];
  sVar31 = param_3[0x15];
  iVar20 = piVar39[0xd];
  sVar32 = param_3[0xd];
  lVar46 = (ulong)(uint)((int)param_3[1] * piVar39[1]) * 0x2000 + 0x400;
  lVar42 = (ulong)(uint)((int)*param_3 * *piVar39) * 0x2000 + 0x400;
  lVar1 = (ulong)(uint)((int)param_3[5] * piVar39[5]) * 0x2000 + 0x400;
  lVar2 = lVar46 + (long)(sVar24 * iVar12) * 0x16a1;
  lVar45 = (-(ulong)((uint)((int)param_3[2] * piVar39[2]) >> 0x1f) & 0xffffe00000000000 |
           (ulong)(uint)((int)param_3[2] * piVar39[2]) << 0xd) + 0x400;
  lVar44 = (-(ulong)((uint)((int)param_3[4] * piVar39[4]) >> 0x1f) & 0xffffe00000000000 |
           (ulong)(uint)((int)param_3[4] * piVar39[4]) << 0xd) + 0x400;
  lVar3 = lVar44 + (long)(sVar29 * iVar17) * 0x16a1;
  lVar4 = lVar45 + (long)(sVar26 * iVar9) * 0x16a1;
  lVar5 = lVar1 + (long)(sVar31 * iVar19) * 0x16a1;
  lVar47 = lVar42 + (long)(sVar22 * iVar10) * 0x16a1;
  lVar37 = (ulong)(uint)((int)param_3[3] * piVar39[3]) * 0x2000 + 0x400;
  lVar6 = lVar37 + (long)(sVar27 * iVar15) * 0x16a1;
  lVar33 = (lVar2 + (long)(sVar25 * iVar13) * 0x2731) * 0x200000 >> 0x20;
  lVar34 = (lVar5 + (long)(sVar32 * iVar20) * 0x2731) * 0x200000 >> 0x20;
  lVar35 = (lVar6 + (long)(sVar28 * iVar16) * 0x2731) * 0x200000 >> 0x20;
  lVar41 = (long)(int)(lVar3 + (long)(sVar30 * iVar18) * 0x2731 >> 0xb);
  lVar48 = (lVar33 + lVar34) * 0xbb6;
  lVar40 = (((lVar47 + (long)(sVar23 * iVar11) * 0x2731) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar36 = (long)(int)(lVar4 + (long)(sVar21 * iVar14) * 0x2731 >> 0xb);
  lVar43 = lVar40 + lVar41 * 0x16a1;
  lVar7 = lVar48 + (lVar33 + lVar35) * 0x2000;
  lVar8 = lVar43 + lVar36 * 0x2731;
  lVar49 = (lVar33 - lVar35) - lVar34;
  lVar40 = lVar40 + lVar41 * -0x2d42;
  lVar33 = *param_4 + param_5;
  *(undefined1 *)(*param_4 + param_5) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar8 + lVar7) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 5) = *(undefined1 *)(lVar38 + ((ulong)(lVar8 - lVar7) >> 0x12 & 0x3ff));
  lVar43 = lVar43 + lVar36 * -0x2731;
  lVar48 = lVar48 + (lVar34 - lVar35) * 0x2000;
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar40 + lVar49 * 0x2000) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 4) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar40 + lVar49 * -0x2000) >> 0x12 & 0x3ff));
  lVar7 = (lVar1 + (long)(sVar31 * iVar19) * -0x2d42) * 0x200000 >> 0x20;
  lVar8 = (lVar46 + (long)(sVar24 * iVar12) * -0x2d42) * 0x200000 >> 0x20;
  lVar37 = (lVar37 + (long)(sVar27 * iVar15) * -0x2d42) * 0x200000 >> 0x20;
  lVar34 = (long)(int)(lVar44 + (long)(sVar29 * iVar17) * -0x2d42 >> 0xb);
  *(undefined1 *)(lVar33 + 2) = *(undefined1 *)(lVar38 + ((ulong)(lVar43 + lVar48) >> 0x12 & 0x3ff))
  ;
  lVar41 = (((lVar42 + (long)(sVar22 * iVar10) * -0x2d42) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar46 = lVar41 + lVar34 * 0x16a1;
  lVar35 = (long)(int)(lVar45 + (long)(sVar26 * iVar9) * -0x2d42 >> 0xb);
  lVar44 = (lVar8 + lVar7) * 0xbb6;
  lVar42 = lVar46 + lVar35 * 0x2731;
  lVar1 = lVar44 + (lVar8 + lVar37) * 0x2000;
  *(undefined1 *)(lVar33 + 3) = *(undefined1 *)(lVar38 + ((ulong)(lVar43 - lVar48) >> 0x12 & 0x3ff))
  ;
  lVar45 = param_4[1];
  lVar43 = (lVar8 - lVar37) - lVar7;
  lVar41 = lVar41 + lVar34 * -0x2d42;
  *(undefined1 *)(lVar45 + param_5) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar42 + lVar1) >> 0x12 & 0x3ff));
  lVar45 = lVar45 + param_5;
  *(undefined1 *)(lVar45 + 5) = *(undefined1 *)(lVar38 + ((ulong)(lVar42 - lVar1) >> 0x12 & 0x3ff));
  lVar46 = lVar46 + lVar35 * -0x2731;
  *(undefined1 *)(lVar45 + 1) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar41 + lVar43 * 0x2000) >> 0x12 & 0x3ff));
  lVar44 = lVar44 + (lVar7 - lVar37) * 0x2000;
  lVar2 = (lVar2 + (long)(sVar25 * iVar13) * -0x2731) * 0x200000 >> 0x20;
  lVar5 = (lVar5 + (long)(sVar32 * iVar20) * -0x2731) * 0x200000 >> 0x20;
  *(undefined1 *)(lVar45 + 4) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar41 + lVar43 * -0x2000) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar45 + 2) = *(undefined1 *)(lVar38 + ((ulong)(lVar46 + lVar44) >> 0x12 & 0x3ff))
  ;
  lVar6 = (lVar6 + (long)(sVar28 * iVar16) * -0x2731) * 0x200000 >> 0x20;
  lVar3 = (long)(int)(lVar3 + (long)(sVar30 * iVar18) * -0x2731 >> 0xb);
  lVar4 = (long)(int)(lVar4 + (long)(sVar21 * iVar14) * -0x2731 >> 0xb);
  lVar47 = (((lVar47 + (long)(sVar23 * iVar11) * -0x2731) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar37 = (lVar2 + lVar5) * 0xbb6;
  lVar42 = lVar47 + lVar3 * 0x16a1;
  *(undefined1 *)(lVar45 + 3) = *(undefined1 *)(lVar38 + ((ulong)(lVar46 - lVar44) >> 0x12 & 0x3ff))
  ;
  lVar46 = lVar37 + (lVar2 + lVar6) * 0x2000;
  lVar1 = lVar42 + lVar4 * 0x2731;
  lVar44 = (lVar2 - lVar6) - lVar5;
  lVar45 = param_4[2] + param_5;
  lVar47 = lVar47 + lVar3 * -0x2d42;
  *(undefined1 *)(param_4[2] + param_5) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar1 + lVar46) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar45 + 5) = *(undefined1 *)(lVar38 + ((ulong)(lVar1 - lVar46) >> 0x12 & 0x3ff));
  lVar37 = lVar37 + (lVar5 - lVar6) * 0x2000;
  lVar42 = lVar42 + lVar4 * -0x2731;
  *(undefined1 *)(lVar45 + 1) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar47 + lVar44 * 0x2000) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar45 + 4) =
       *(undefined1 *)(lVar38 + ((ulong)(lVar47 + lVar44 * -0x2000) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar45 + 2) = *(undefined1 *)(lVar38 + ((ulong)(lVar42 + lVar37) >> 0x12 & 0x3ff))
  ;
  *(undefined1 *)(lVar45 + 3) = *(undefined1 *)(lVar38 + ((ulong)(lVar42 - lVar37) >> 0x12 & 0x3ff))
  ;
  return;
}


static lift_fn_register lift_reg_jpeg_idct_6x3(0x8b2e5cUL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_6x3));
