#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_merged_upsampler @ 0x98b5c8

void lift_c_jinit_merged_upsampler(long param_1) LIFT_C_LABEL("jinit_merged_upsampler");
void lift_c_jinit_merged_upsampler(long param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  code *pcVar9;
  long lVar10;
  qword *pqVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  
  puVar4 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x58);
  iVar1 = *(int *)(param_1 + 0x88);
  iVar2 = *(int *)(param_1 + 0x90);
  iVar3 = *(int *)(param_1 + 0x1a4);
  *(undefined8 **)(param_1 + 0x280) = puVar4;
  *(undefined4 *)(puVar4 + 2) = 0;
  *puVar4 = (undefined8)(lift_code_addr(LAB_0098b0f0));
  *(int *)((long)puVar4 + 0x4c) = iVar2 * iVar1;
  if (iVar3 == 2) {
    lVar16 = *(long *)(param_1 + 8);
    puVar4[1] = (undefined8)(lift_code_addr(LAB_0098b4a8));
    pcVar9 = (code *)(*(void **)(lVar16 + 8));
    puVar4[3] = (undefined8)(lift_code_addr(LAB_0098b2a8));
    uVar5 = lift_fcall((unsigned long)((unsigned long)pcVar9), param_1,1);
    puVar4[8] = (undefined8)(uVar5);
  }
  else {
    puVar4[8] = (undefined8)(0);
    puVar4[1] = (undefined8)(lift_code_addr(LAB_0098b104));
    puVar4[3] = (undefined8)(lift_code_addr(LAB_0098b158));
  }
  lVar16 = *(long *)(param_1 + 0x280);
  if (*(int *)(param_1 + 0x3c) == 7) {
    uVar5 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x400);
    puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
    *(undefined8 *)(lVar16 + 0x20) = uVar5;
    uVar5 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x400);
    puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
    *(undefined8 *)(lVar16 + 0x28) = uVar5;
    uVar5 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
    puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
    *(undefined8 *)(lVar16 + 0x30) = uVar5;
    lVar6 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
    *(long *)(lVar16 + 0x38) = lVar6;
    lVar14 = *(long *)(lVar16 + 0x20);
    lVar10 = 0x589980;
    lVar13 = *(long *)(lVar16 + 0x28);
    pqVar11 = (qword *)(&QWORD_00b6d180);
    lVar12 = *(long *)(lVar16 + 0x30);
    lVar8 = -0x1c52200;
    lVar7 = -0x1666980;
    lVar16 = 0;
    do {
      *(int *)(lVar14 + lVar16 * 4) = (int)((ulong)lVar7 >> 0x10);
      *(int *)(lVar13 + lVar16 * 4) = (int)((ulong)lVar8 >> 0x10);
      *(qword **)(lVar12 + lVar16 * 8) = pqVar11;
      *(long *)(lVar6 + lVar16 * 8) = lVar10;
      lVar16 = lVar16 + 1;
      lVar7 = lVar7 + 0x2cdd3;
      lVar8 = lVar8 + 0x38b44;
      pqVar11 = (qword *)((long)((unsigned char *)pqVar11) + -0x16da3);
      lVar10 = lVar10 + -0xb033;
    } while (lVar16 != 0x100);
    return;
  }
  uVar5 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)));
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar16 + 0x20) = uVar5;
  uVar5 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x400);
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar16 + 0x28) = uVar5;
  uVar5 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar16 + 0x30) = uVar5;
  lVar6 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
  *(long *)(lVar16 + 0x38) = lVar6;
  lVar15 = *(long *)(lVar16 + 0x20);
  lVar12 = 0x2c8c80;
  lVar14 = *(long *)(lVar16 + 0x28);
  lVar10 = 0x5b6900;
  lVar13 = *(long *)(lVar16 + 0x30);
  lVar8 = -0xe25100;
  lVar7 = -0xb2f480;
  lVar16 = 0;
  do {
    *(int *)(lVar15 + lVar16 * 4) = (int)((ulong)lVar7 >> 0x10);
    *(int *)(lVar14 + lVar16 * 4) = (int)((ulong)lVar8 >> 0x10);
    *(long *)(lVar13 + lVar16 * 8) = lVar10;
    *(long *)(lVar6 + lVar16 * 8) = lVar12;
    lVar16 = lVar16 + 1;
    lVar7 = lVar7 + 0x166e9;
    lVar8 = lVar8 + 0x1c5a2;
    lVar10 = lVar10 + -0xb6d2;
    lVar12 = lVar12 + -0x5819;
  } while (lVar16 != 0x100);
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_merged_upsampler_88b5c8(0x88b5c8UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_merged_upsampler));
