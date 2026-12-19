#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0099d09c(long param_1) LIFT_C_LABEL("FUN_0099d09c");
extern "C" void FUN_0099d19c(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099d19c");
// jinit_color_deconverter @ 0x99dfbc

void lift_c_jinit_color_deconverter(long *param_1) LIFT_C_LABEL("jinit_color_deconverter");
void lift_c_jinit_color_deconverter(long *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  long lVar5;
  int iVar6;
  undefined8 *puVar7;
  uint uVar8;
  undefined4 *puVar10;
  undefined4 *puVar9;
  long lVar11;
  long lVar12;
  qword *pqVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  
  puVar3 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x38);
  uVar1 = *(uint *)((long)param_1 + 0x3c);
  param_1[0x51] = (long)puVar3;
  *puVar3 = (undefined8)(lift_code_addr(LAB_0099dfa0));
  switch(uVar1) {
  case 1:
    if ((int)param_1[7] != 1) {
LAB_0099e0cc:
      puVar7 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar7 + 5) = 0xb;
      lift_fcall((unsigned long)(*puVar7), param_1);
      uVar1 = *(uint *)((long)param_1 + 0x3c);
      break;
    }
    if (*(int *)((long)param_1 + 0x18c) != 0) goto LAB_0099e024;
    uVar8 = *(uint *)(param_1 + 8);
    switch(uVar8) {
    case 1:
      *(undefined4 *)(param_1 + 0x12) = 1;
      iVar6 = 1;
      goto LAB_0099e2ac;
    case 2:
      *(undefined4 *)(param_1 + 0x12) = 3;
      goto switchD_0099e1a8_caseD_1;
    default:
      goto switchD_0099e0bc_caseD_3;
    case 4:
      *(undefined4 *)(param_1 + 0x12) = 4;
      break;
    case 6:
      *(undefined4 *)(param_1 + 0x12) = 3;
    }
    goto switchD_0099e1a8_caseD_4;
  case 2:
  case 3:
  case 6:
  case 7:
    if ((int)param_1[7] != 3) goto LAB_0099e0cc;
    break;
  case 4:
  case 5:
    if ((int)param_1[7] != 4) {
      puVar7 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar7 + 5) = 0xb;
      lift_fcall((unsigned long)(*puVar7), param_1);
      uVar1 = *(uint *)((long)param_1 + 0x3c);
    }
    break;
  default:
    if ((int)param_1[7] < 1) goto LAB_0099e0cc;
  }
  if ((*(int *)((long)param_1 + 0x18c) != 0) && ((uVar1 & 0xfffffffb) != 2)) {
LAB_0099e024:
    puVar7 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar7 + 5) = 0x1c;
    lift_fcall((unsigned long)(*puVar7), param_1);
    uVar1 = *(uint *)((long)param_1 + 0x3c);
  }
  uVar8 = *(uint *)(param_1 + 8);
  switch(uVar8) {
  case 1:
    *(undefined4 *)(param_1 + 0x12) = 1;
    switch(uVar1) {
    case 1:
    case 3:
    case 7:
      iVar6 = (int)param_1[7];
LAB_0099e2ac:
      puVar3[1] = (undefined8)(lift_code_addr(LAB_0099dfa4));
      if (1 < iVar6) {
        lVar18 = param_1[0x26];
        puVar9 = (undefined4 *)(lVar18 + 0x94);
        do {
          puVar10 = (undefined4 *)(puVar9 + 0x18);
          *puVar9 = 0;
          puVar9 = (undefined4 *)(puVar10);
        } while (puVar10 != (undefined4 *)(lVar18 + (ulong)(iVar6 - 2) * 0x60 + 0xf4));
      }
      break;
    case 2:
      if (*(int *)((long)param_1 + 0x18c) == 0) {
        puVar3[1] = (undefined8)(lift_code_addr(LAB_0099d25c));
      }
      else if (*(int *)((long)param_1 + 0x18c) == 1) {
        puVar3[1] = (undefined8)(lift_code_addr(LAB_0099d784));
      }
      else {
        puVar3 = (undefined8 *)*param_1;
        *(undefined4 *)(puVar3 + 5) = 0x1c;
        lift_fcall((unsigned long)(*puVar3), param_1);
      }
      lVar18 = param_1[0x51];
      lVar14 = lift_icall((void *)(param_1[1]), param_1,1,0x1800);
      *(long *)(lVar18 + 0x30) = lVar14;
      lVar5 = 0x8000;
      lVar12 = 0;
      lVar11 = 0;
      lVar18 = 0;
      do {
        lVar15 = lVar14 + lVar18 * 8;
        *(long *)(lVar14 + lVar18 * 8) = lVar11;
        lVar18 = lVar18 + 1;
        *(long *)(lVar15 + 0x800) = lVar12;
        *(long *)(lVar15 + 0x1000) = lVar5;
        lVar11 = lVar11 + 0x4c8b;
        lVar12 = lVar12 + 0x9646;
        lVar5 = lVar5 + 0x1d2f;
      } while (lVar18 != 0x100);
      break;
    default:
      goto switchD_0099e1a8_caseD_4;
    }
    goto LAB_0099e070;
  case 2:
    *(undefined4 *)(param_1 + 0x12) = 3;
    switch(uVar1) {
    case 1:
switchD_0099e1a8_caseD_1:
      puVar3[1] = (undefined8)(lift_code_addr(LAB_0099dc20));
      break;
    case 2:
switchD_0099e1a8_caseD_2:
      if (*(int *)((long)param_1 + 0x18c) == 0) {
        puVar3[1] = (undefined8)(lift_code_addr(LAB_0099d81c));
        break;
      }
      if (*(int *)((long)param_1 + 0x18c) == 1) {
        puVar3[1] = (undefined8)(lift_code_addr(LAB_0099d2e0));
        break;
      }
      goto switchD_0099e1a8_caseD_4;
    case 3:
      puVar3[1] = (undefined8)(lift_code_addr((const void *)FUN_0099d19c));
      FUN_0099d09c((long)(param_1));
      break;
    default:
      goto switchD_0099e1a8_caseD_4;
    case 7:
      puVar7 = (undefined8 *)param_1[1];
      puVar3[1] = (undefined8)(lift_code_addr((const void *)FUN_0099d19c));
      lVar18 = param_1[0x51];
      uVar4 = lift_fcall((unsigned long)(*puVar7), param_1,1,0x400);
      puVar3 = (undefined8 *)param_1[1];
      *(undefined8 *)(lVar18 + 0x10) = uVar4;
      uVar4 = lift_fcall((unsigned long)(*puVar3), param_1,1,0x400);
      puVar3 = (undefined8 *)param_1[1];
      *(undefined8 *)(lVar18 + 0x18) = uVar4;
      uVar4 = lift_fcall((unsigned long)(*puVar3), param_1,1,0x800);
      puVar3 = (undefined8 *)param_1[1];
      *(undefined8 *)(lVar18 + 0x20) = uVar4;
      lVar5 = lift_fcall((unsigned long)(*puVar3), param_1,1,0x800);
      *(long *)(lVar18 + 0x28) = lVar5;
      lVar17 = *(long *)(lVar18 + 0x10);
      lVar14 = 0x589980;
      lVar16 = *(long *)(lVar18 + 0x18);
      pqVar13 = (qword *)(&QWORD_00b6d180);
      lVar15 = *(long *)(lVar18 + 0x20);
      lVar12 = -0x1c52200;
      lVar11 = -0x1666980;
      lVar18 = 0;
      do {
        *(int *)(lVar17 + lVar18 * 4) = (int)((ulong)lVar11 >> 0x10);
        *(int *)(lVar16 + lVar18 * 4) = (int)((ulong)lVar12 >> 0x10);
        *(qword **)(lVar15 + lVar18 * 8) = pqVar13;
        *(long *)(lVar5 + lVar18 * 8) = lVar14;
        lVar18 = lVar18 + 1;
        lVar11 = lVar11 + 0x2cdd3;
        lVar12 = lVar12 + 0x38b44;
        pqVar13 = (qword *)((long)((unsigned char *)pqVar13) + -0x16da3);
        lVar14 = lVar14 + -0xb033;
      } while (lVar18 != 0x100);
    }
    goto LAB_0099e070;
  default:
switchD_0099e0bc_caseD_3:
    if (uVar8 == uVar1) {
      *(int *)(param_1 + 0x12) = (int)param_1[7];
LAB_0099e214:
      puVar3[1] = (undefined8)(lift_code_addr(LAB_0099dba8));
      goto LAB_0099e070;
    }
    break;
  case 4:
    *(undefined4 *)(param_1 + 0x12) = 4;
    if (uVar1 == 4) goto LAB_0099e214;
    if (uVar1 == 5) {
      puVar3[1] = (undefined8)(lift_code_addr(LAB_0099dec0));
      FUN_0099d09c((long)(param_1));
      goto LAB_0099e070;
    }
    break;
  case 6:
    *(undefined4 *)(param_1 + 0x12) = 3;
    if (uVar1 == 6) goto switchD_0099e1a8_caseD_2;
  }
switchD_0099e1a8_caseD_4:
  puVar3 = (undefined8 *)*param_1;
  *(undefined4 *)(puVar3 + 5) = 0x1c;
  lift_fcall((unsigned long)(*puVar3), param_1);
LAB_0099e070:
  uVar2 = 1;
  if (*(int *)((long)param_1 + 0x6c) == 0) {
    uVar2 = (undefined4)param_1[0x12];
  }
  *(undefined4 *)((long)param_1 + 0x94) = uVar2;
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_color_deconverter_89dfbc(0x89dfbcUL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_color_deconverter));
