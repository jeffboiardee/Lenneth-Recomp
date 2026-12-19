#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFontConfig @ 0x3e6364

/* CSprSSBP_StInfoSSAE_setFontConfig(char*, StFontLabel*, int) */

void __thiscall
CSprSSBP_StInfoSSAE_setFontConfig(StInfoSSAE *self,char *param_1,StFontLabel *param_2,int param_3)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  undefined4 uVar16;
  char *pcVar17;
  double dVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  
  /* NOTE: hand-fixed: the tail call passes stale w2/w3 to AddFont, which ignores them (it reads only w4). */
  iVar14 = 0;
  iVar15 = param_3;
  if (param_3 - 0x22U < 0x15) {
    lVar1 = (long)(int)(param_3 - 0x22U);
    iVar11 = atoi(((char **)&PTR_s_0_00a4ede7_0x32_00b792d8)[lVar1 * 0x11]);
    pcVar17 = ((char **)&PTR_s_2_009cb46f_5_00b792e0)[lVar1 * 0x11];
    *(int *)(((unsigned char *)param_2) + 0x18) = iVar11;
    iVar11 = atoi(pcVar17);
    pcVar17 = ((char **)&PTR_DAT_00b792e8)[lVar1 * 0x11];
    ((unsigned char *)param_2)[0x24] = (unsigned char)(iVar11 != 0);
    iVar11 = atoi(pcVar17);
    iVar12 = atoi(((char **)&PTR_s_8_009dbcf2_0x10_00b792f0)[lVar1 * 0x11]);
    uVar13 = (decltype(uVar13))atoi(((char **)&PTR_s_8_009dbcf2_0x10_00b792f8)[lVar1 * 0x11]);
    pcVar17 = ((char **)&PTR_s_0_00a4ede7_0x32_00b79300)[lVar1 * 0x11];
    *(uint *)(((unsigned char *)param_2) + 0x2c) = iVar11 << 0x10 | iVar12 << 8 | uVar13 | 0xff000000;
    iVar11 = atoi(pcVar17);
    pcVar17 = ((char **)&PTR_DAT_00b79308)[lVar1 * 0x11];
    ((unsigned char *)param_2)[0x30] = (unsigned char)(iVar11 != 0);
    iVar11 = atoi(pcVar17);
    iVar12 = atoi(((char **)&PTR_DAT_00b79310)[lVar1 * 0x11]);
    uVar13 = (decltype(uVar13))atoi(((char **)&PTR_DAT_00b79318)[lVar1 * 0x11]);
    pcVar17 = ((char **)&PTR_s_1_009cb468_5_00b79320)[lVar1 * 0x11];
    *(uint *)(((unsigned char *)param_2) + 0x34) = iVar11 << 0x10 | iVar12 << 8 | uVar13 | 0xff000000;
    iVar11 = atoi(pcVar17);
    pcVar17 = ((char **)&PTR_s_0_00a4ede7_0x32_00b79328)[lVar1 * 0x11];
    *(int *)(((unsigned char *)param_2) + 0x44) = iVar11;
    iVar11 = atoi(pcVar17);
    pcVar17 = ((char **)&PTR_DAT_00b79330)[lVar1 * 0x11];
    *(float *)(((unsigned char *)param_2) + 0x4c) = (float)iVar11;
    iVar11 = atoi(pcVar17);
    *(int *)(((unsigned char *)param_2) + 0x1c) = iVar11;
    iVar11 = atoi(pcVar17);
    pcVar17 = ((char **)&PTR_s_1_009cb468_5_00b79338)[lVar1 * 0x11];
    *(int *)(((unsigned char *)param_2) + 0x20) = iVar11;
    dVar18 = atof(pcVar17);
    *(float *)(((unsigned char *)param_2) + 0x3c) = (float)dVar18;
    dVar18 = atof(pcVar17);
    pcVar17 = ((char **)&PTR_DAT_00b79340)[lVar1 * 0x11];
    *(float *)(((unsigned char *)param_2) + 0x40) = (float)dVar18;
    iVar11 = atoi(pcVar17);
    iVar12 = atoi(((char **)&PTR_DAT_00b79348)[lVar1 * 0x11]);
    uVar13 = (decltype(uVar13))atoi(((char **)&PTR_DAT_00b79350)[lVar1 * 0x11]);
    *(uint *)(((unsigned char *)param_2) + 0x38) = iVar11 << 0x10 | iVar12 << 8 | uVar13 | 0xff000000;
    *(undefined4 *)(((unsigned char *)param_2) + 0x48) = 1;
  }
  uVar19 = (decltype(uVar19))lift_load(&DAT_009c74d0, 0, 8);
  uVar10 = (decltype(uVar10))lift_load(&DAT_009c7478, 0, 8);
  uVar9 = (decltype(uVar9))lift_load(&DAT_009c7460, 0, 8);
  uVar8 = (decltype(uVar8))lift_load(&DAT_009c7458, 0, 8);
  uVar7 = (decltype(uVar7))lift_load(&DAT_009c7438, 0, 8);
  uVar6 = (decltype(uVar6))lift_load(&DAT_009c73f8, 0, 8);
  uVar5 = (decltype(uVar5))lift_load(&DAT_009c73e0, 0, 8);
  uVar4 = (decltype(uVar4))lift_load(&DAT_009c73c8, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009c73b0, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009c7390, 0, 8);
  uVar21 = (decltype(uVar21))lift_load(&DAT_009c7380, 0, 8);
  uVar20 = (decltype(uVar20))lift_load(&DAT_009c7360, 0, 8);
  switch(param_3) {
  case 0:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7370, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x24;
    break;
  case 1:
  case 0x16:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    goto LAB_003e6b0c;
  case 2:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7390, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    uVar16 = 0x40400000;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e6d70;
  case 3:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74e0, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x16;
    break;
  case 4:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = lift_load(&DAT_009c74d8, 0, 8);
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar8;
    goto LAB_003e7130;
  case 5:
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = 0xffffffffff000000;
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = 0x3f47ae143f47ae14;
    goto LAB_003e677c;
  case 6:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar19 = (decltype(uVar19))lift_load(&DAT_009c74d0, 0, 8);
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = 0xffffffffff000000;
LAB_003e677c:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar19;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x0;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xff000000;
    uVar16 = 0x39;
    break;
  case 7:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = 0xffffffffff000000;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74c8, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xff000000;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x0;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x28;
    break;
  case 8:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74c0, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffc0c0c0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x1a;
    break;
  case 9:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f400000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar16 = 0xffdddddd;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    goto LAB_003e6b14;
  case 10:
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73f8, 0, 8);
    goto LAB_003e6e40;
  case 0xb:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar6;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74b8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar16 = 0xff8bcc8b;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    goto LAB_003e6f84;
  case 0xc:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = lift_load(&DAT_009c74b0, 0, 8);
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = 0x3fa666663fa66666;
    goto LAB_003e6fc8;
  case 0xd:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73b0, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    uVar16 = 0x40400000;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e701c;
  case 0xe:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74a8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    uVar16 = 0xc0e00000;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e6a78;
  case 0xf:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7398, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffc0c0c0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x20;
    goto LAB_003e7364;
  case 0x10:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73b8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar16 = 0xffeeeeee;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c74a0, 0, 8);
    goto LAB_003e71f4;
  case 0x11:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7418, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x1e;
    goto LAB_003e7364;
  case 0x12:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73c8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffc0c0c0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    uVar16 = 0x40400000;
LAB_003e6a78:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
    uVar16 = 0x18;
    break;
  case 0x13:
  case 0x47:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73b0, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    uVar16 = 0x40400000;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e6608;
  case 0x14:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    goto LAB_003e6c18;
  case 0x15:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7498, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x22;
    break;
  case 0x17:
  case 0x3c:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7410, 0, 8);
    goto LAB_003e6b0c;
  case 0x18:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7490, 0, 8);
LAB_003e6b0c:
    uVar16 = 0xffb2b2b2;
LAB_003e6b14:
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = uVar16;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
LAB_003e6b24:
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
LAB_003e6b28:
    uVar16 = 0xc0e00000;
LAB_003e6b2c:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
    uVar16 = 0x14;
    break;
  case 0x19:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7478, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7488, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x3fc00000;
    uVar16 = 0x2d;
    break;
  case 0x1a:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73c8, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    goto LAB_003e6bec;
  case 0x1b:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73c8, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7480, 0, 8);
LAB_003e6bec:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x18;
    goto LAB_003e7364;
  case 0x1c:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = 0x3fb333333fb33333;
LAB_003e6c18:
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0xc0e00000;
LAB_003e6eac:
    uVar16 = 0x14;
    goto LAB_003e7364;
  case 0x1d:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f400000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar10;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    uVar16 = 0x2d;
    break;
  case 0x1e:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7398, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a0, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffa2b4b8;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    uVar16 = 0x40400000;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e724c;
  case 0x1f:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7470, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x19;
    break;
  case 0x20:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7468, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    uVar16 = 0x3fc00000;
LAB_003e6d70:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
LAB_003e70ac:
    uVar16 = 0x1c;
    break;
  case 0x21:
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = 0x3f99999a3f99999a;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    goto LAB_003e6b28;
  case 0x22:
  case 0x23:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x2a:
  case 0x2d:
  case 0x2f:
  case 0x30:
  case 0x35:
    goto switchD_003e6520_caseD_22;
  case 0x24:
    *(undefined8 *)(((unsigned char *)param_2) + 0x1c) = lift_load(&DAT_009c7460, 0, 8);
    goto switchD_003e6520_caseD_22;
  case 0x28:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0xc1100000;
    *(undefined8 *)(((unsigned char *)param_2) + 0x1c) = uVar9;
    goto switchD_003e6520_caseD_22;
  case 0x29:
  case 0x2b:
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = lift_load(&DAT_009c7458, 0, 8);
    goto switchD_003e6520_caseD_22;
  case 0x2c:
    *(undefined4 *)(((unsigned char *)param_2) + 0x38) = 0x4c454545;
    goto switchD_003e6520_caseD_22;
  case 0x2e:
    *(undefined8 *)(((unsigned char *)param_2) + 0x1c) = lift_load(&DAT_009c7450, 0, 8);
    goto switchD_003e6520_caseD_22;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x36:
    *(undefined8 *)(((unsigned char *)param_2) + 0x1c) = lift_load(&DAT_009c7448, 0, 8);
    goto switchD_003e6520_caseD_22;
  case 0x37:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = lift_load(&DAT_009c7430, 0, 8);
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7440, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar7;
    uVar16 = 0xff000000;
    goto LAB_003e7054;
  case 0x38:
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7428, 0, 8);
LAB_003e6e40:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    uVar21 = (decltype(uVar21))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar21;
LAB_003e6f7c:
    uVar16 = 0xffb2b2b2;
LAB_003e6f84:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = uVar16;
    uVar16 = 0x1b;
    break;
  case 0x39:
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = 0x3f59999a3f59999a;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7420, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d0, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffeeeeee;
    goto LAB_003e6eac;
  case 0x3a:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    uVar16 = 0xc1100000;
    goto LAB_003e6b2c;
  case 0x3b:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7418, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40800000;
    uVar16 = 0x1e;
    break;
  case 0x3d:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar3;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7408, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    goto LAB_003e6f7c;
  case 0x3e:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar2;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
LAB_003e6fc8:
    uVar16 = 0xffb2b2b2;
LAB_003e70a0:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = uVar16;
    goto LAB_003e70ac;
  case 0x3f:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar6;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7400, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar16 = 0xc0800000;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
LAB_003e701c:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
    uVar16 = 0x1b;
    break;
  case 0x40:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73f0, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar16 = 0xffb2b2b2;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
LAB_003e7054:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = uVar16;
    uVar16 = 0x23;
    goto LAB_003e7364;
  case 0x41:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar2;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar16 = 0xffcccccc;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    goto LAB_003e70a0;
  case 0x42:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar4;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffc0c0c0;
    uVar16 = 0x18;
    break;
  case 0x43:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar5;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73e8, 0, 8);
LAB_003e7130:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffcccccc;
    uVar16 = 0x17;
    break;
  case 0x44:
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = 0xffffffffff000000;
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = 0x3f3d70a43f3d70a4;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x0;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xff000000;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    goto LAB_003e6b24;
  case 0x45:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73c8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73d0, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb8b8b8;
    uVar16 = 0x18;
    goto LAB_003e7364;
  case 0x46:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73b8, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar16 = 0xff767676;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73c0, 0, 8);
LAB_003e71f4:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = uVar16;
    uVar16 = 0x19;
    goto LAB_003e7364;
  case 0x48:
  case 0x49:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73b0, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    uVar16 = 0x3f800000;
LAB_003e6608:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
    uVar16 = 0x1b;
    goto LAB_003e7364;
  case 0x4a:
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7398, 0, 8);
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a0, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffa2b4b8;
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c73a8, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    uVar16 = 0x40000000;
LAB_003e724c:
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = uVar16;
    uVar16 = 0x20;
    break;
  default:
    uVar16 = 0x26;
    *(undefined4 *)(((unsigned char *)param_2) + 0x44) = 0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x48) = 0;
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x1;
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    goto LAB_003e7318;
  case 100:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x1;
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined4 *)(((unsigned char *)param_2) + 0x44) = 2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    *(undefined4 *)(((unsigned char *)param_2) + 0x20) = 0x26;
    goto switchD_003e6520_caseD_22;
  case 0x65:
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x1;
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined4 *)(((unsigned char *)param_2) + 0x44) = 1;
    goto LAB_003e72e0;
  case 0x66:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined4 *)(((unsigned char *)param_2) + 0x44) = 2;
LAB_003e72e0:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar21;
    *(undefined4 *)(((unsigned char *)param_2) + 0x20) = 0x1c;
    goto switchD_003e6520_caseD_22;
  case 0x67:
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7390, 0, 8);
    goto LAB_003e72f4;
  case 0x68:
  case 0x6a:
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7380, 0, 8);
LAB_003e72f4:
    uVar16 = 0x1c;
LAB_003e7310:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    *(undefined4 *)(((unsigned char *)param_2) + 0x44) = 1;
LAB_003e7318:
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    *(undefined4 *)(((unsigned char *)param_2) + 0x20) = uVar16;
    goto switchD_003e6520_caseD_22;
  case 0x69:
    uVar16 = 0x30;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7388, 0, 8);
    goto LAB_003e7310;
  case 0x6b:
    ((unsigned char *)param_2)[0x24] = (unsigned char)0x1;
    uVar20 = (decltype(uVar20))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)param_2) + 0x3c) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7370, 0, 8);
    *(undefined4 *)(((unsigned char *)param_2) + 0x2c) = 0xffb2b2b2;
    *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar20;
    uVar20 = (decltype(uVar20))lift_load(&DAT_009c7378, 0, 8);
    ((unsigned char *)param_2)[0x30] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)param_2) + 0x4c) = 0x40400000;
    uVar16 = 0x24;
LAB_003e7364:
    *(undefined8 *)(((unsigned char *)param_2) + 0x34) = uVar20;
    uVar20 = 0x100000001;
  }
  *(undefined4 *)(((unsigned char *)param_2) + 0x20) = uVar16;
  *(undefined8 *)(((unsigned char *)param_2) + 0x44) = uVar20;
switchD_003e6520_caseD_22:
  CSprSSBP_StInfoSSAE_AddFont(self,param_1,iVar14,iVar15,100);
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_setFontConfig(0x2e6364UL, (void *)static_cast<void (*)(StInfoSSAE *, char *, StFontLabel *, int)>(&CSprSSBP_StInfoSSAE_setFontConfig));
