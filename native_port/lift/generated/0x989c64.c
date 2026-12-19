#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_calc_output_dimensions @ 0x989c64

void lift_c_jpeg_calc_output_dimensions(long *param_1) LIFT_C_LABEL("jpeg_calc_output_dimensions");
void lift_c_jpeg_calc_output_dimensions(long *param_1)

{
  int iVar1;
  int iVar2;
  long lVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  int iVar8;
  long lVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  if (*(int *)((long)param_1 + 0x24) != 0xca) {
    lVar9 = *param_1;
    *(int *)(lVar9 + 0x2c) = *(int *)((long)param_1 + 0x24);
    *(undefined4 *)(lVar9 + 0x28) = 0x15;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  jpeg_core_output_dimensions(param_1);
  lVar9 = param_1[0x26];
  iVar5 = (int)param_1[7];
  if (0 < iVar5) {
    lVar3 = param_1[0x35];
    iVar12 = *(int *)((long)param_1 + 100);
    iVar6 = *(int *)((long)param_1 + 0x1ac);
    lVar7 = lVar9;
    do {
      iVar10 = 1;
      if (iVar12 == 0) {
        for (; iVar8 = iVar10 * (int)lVar3, iVar8 < 5; iVar10 = iVar10 << 1) {
          iVar11 = iVar10 * *(int *)(lVar7 + 8) * 2;
          iVar1 = 0;
          if (iVar11 != 0) {
            iVar1 = (int)param_1[0x34] / iVar11;
          }
          if ((int)param_1[0x34] != iVar1 * iVar11) break;
        }
      }
      else {
        for (; iVar8 = iVar10 * (int)lVar3, iVar8 < 9; iVar10 = iVar10 << 1) {
          iVar11 = iVar10 * *(int *)(lVar7 + 8) * 2;
          iVar1 = 0;
          if (iVar11 != 0) {
            iVar1 = (int)param_1[0x34] / iVar11;
          }
          if ((int)param_1[0x34] != iVar1 * iVar11) break;
        }
      }
      *(int *)(lVar7 + 0x24) = iVar8;
      iVar10 = 1;
      if (iVar12 == 0) {
        for (; iVar11 = iVar10 * iVar6, iVar11 < 5; iVar10 = iVar10 << 1) {
          iVar1 = iVar10 * *(int *)(lVar7 + 0xc) * 2;
          iVar2 = 0;
          if (iVar1 != 0) {
            iVar2 = *(int *)((long)param_1 + 0x1a4) / iVar1;
          }
          if (*(int *)((long)param_1 + 0x1a4) != iVar2 * iVar1) break;
        }
LAB_00989d50:
        iVar10 = iVar11 * 2;
        *(int *)(lVar7 + 0x28) = iVar11;
        if (iVar8 <= iVar10) goto LAB_00989ec4;
LAB_00989d60:
        *(int *)(lVar7 + 0x24) = iVar10;
      }
      else {
        for (; iVar11 = iVar10 * iVar6, iVar11 < 9; iVar10 = iVar10 << 1) {
          iVar1 = iVar10 * *(int *)(lVar7 + 0xc) * 2;
          iVar2 = 0;
          if (iVar1 != 0) {
            iVar2 = *(int *)((long)param_1 + 0x1a4) / iVar1;
          }
          if (*(int *)((long)param_1 + 0x1a4) != iVar2 * iVar1) goto LAB_00989d50;
        }
        iVar10 = iVar11 * 2;
        *(int *)(lVar7 + 0x28) = iVar11;
        if (iVar10 < iVar8) goto LAB_00989d60;
LAB_00989ec4:
        if (iVar8 * 2 < iVar11) {
          *(int *)(lVar7 + 0x28) = iVar8 * 2;
        }
      }
      lVar7 = lVar7 + 0x60;
    } while (lVar7 != lVar9 + ((ulong)(iVar5 - 1) + 1) * 0x60);
    iVar12 = 0;
    do {
      iVar12 = iVar12 + 1;
      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 6) *
                            (long)(*(int *)(lVar9 + 8) * *(int *)(lVar9 + 0x24)),
                            (long)((int)param_1[0x34] * *(int *)((long)param_1 + 0x22c)));
      *(undefined4 *)(lVar9 + 0x2c) = uVar4;
      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)((long)param_1 + 0x34) *
                            (long)(*(int *)(lVar9 + 0xc) * *(int *)(lVar9 + 0x28)),
                            (long)(*(int *)((long)param_1 + 0x1a4) * *(int *)((long)param_1 + 0x22c)
                                  ));
      *(undefined4 *)(lVar9 + 0x30) = uVar4;
      iVar5 = (int)param_1[7];
      lVar9 = lVar9 + 0x60;
    } while (iVar12 < iVar5);
  }
  switch((int)param_1[8]) {
  case 1:
    iVar12 = 1;
    *(undefined4 *)(param_1 + 0x12) = 1;
    break;
  case 2:
  case 3:
  case 6:
  case 7:
    iVar12 = 3;
    *(undefined4 *)(param_1 + 0x12) = 3;
    break;
  case 4:
  case 5:
    iVar12 = 4;
    *(undefined4 *)(param_1 + 0x12) = 4;
    break;
  default:
    *(int *)(param_1 + 0x12) = iVar5;
    iVar12 = iVar5;
  }
  iVar6 = iVar12;
  if (*(int *)((long)param_1 + 0x6c) != 0) {
    iVar6 = 1;
  }
  *(int *)((long)param_1 + 0x94) = iVar6;
  if (((int)param_1[0x32] == 0) && ((*(uint *)((long)param_1 + 0x3c) & 0xfffffffb) == 3)) {
    if ((iVar5 != 3) || ((int)param_1[8] != 2)) {
      *(undefined4 *)(param_1 + 0x13) = 1;
      return;
    }
    if (((((iVar12 == 3) && (*(int *)((long)param_1 + 0x18c) == 0)) &&
         (lVar9 = param_1[0x26], *(int *)(lVar9 + 8) == 2)) &&
        ((((*(int *)(lVar9 + 0x68) == 1 && (*(int *)(lVar9 + 200) == 1)) &&
          ((*(int *)(lVar9 + 0xc) < 3 &&
           ((*(int *)(lVar9 + 0x6c) == 1 && (*(int *)(lVar9 + 0xcc) == 1)))))) &&
         (iVar5 = *(int *)(lVar9 + 0x24), iVar5 == (int)param_1[0x35])))) &&
       ((((iVar5 == *(int *)(lVar9 + 0x84) && (iVar5 == *(int *)(lVar9 + 0xe4))) &&
         (iVar5 = *(int *)(lVar9 + 0x28), iVar5 == *(int *)((long)param_1 + 0x1ac))) &&
        ((iVar5 == *(int *)(lVar9 + 0x88) && (iVar5 == *(int *)(lVar9 + 0xe8))))))) {
      *(undefined4 *)(param_1 + 0x13) = *(undefined4 *)((long)param_1 + 0x1a4);
      return;
    }
  }
  *(undefined4 *)(param_1 + 0x13) = 1;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_calc_output_dimensions_889c64(0x889c64UL, (void *)static_cast<void (*)(long *)>(&lift_c_jpeg_calc_output_dimensions));
