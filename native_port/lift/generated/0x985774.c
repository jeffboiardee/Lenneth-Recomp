#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00985298(long *param_1) LIFT_C_LABEL("FUN_00985298");
// FUN_00985774 @ 0x985774

undefined8 FUN_00985774(long *param_1) LIFT_C_LABEL("FUN_00985774");
undefined8 FUN_00985774(long *param_1)

{
  long lVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  long lVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  long lVar11;
  int iVar12;
  
  uVar3 = 2;
  lVar11 = param_1[0x4c];
  if (*(int *)(lVar11 + 0x24) == 0) {
    do {
      while( true ) {
        uVar3 = lift_icall((void *)(param_1[0x4d] + 8), param_1);
        if ((int)uVar3 != 1) {
          if ((int)uVar3 != 2) {
            return uVar3;
          }
          *(undefined4 *)(lVar11 + 0x24) = 1;
          if (*(int *)(lVar11 + 0x28) == 0) {
            if (*(int *)((long)param_1 + 0xac) < *(int *)((long)param_1 + 0xb4)) {
              *(int *)((long)param_1 + 0xb4) = *(int *)((long)param_1 + 0xac);
            }
          }
          else if (*(int *)(param_1[0x4d] + 0x1c) != 0) {
            puVar6 = (undefined8 *)*param_1;
            *(undefined4 *)(puVar6 + 5) = 0x3e;
            lift_fcall((unsigned long)(*puVar6), param_1);
          }
          return 2;
        }
        if (*(int *)(lVar11 + 0x28) == 0) break;
        if (*(int *)(lVar11 + 0x28) == 1) {
          if ((0xffdc < *(uint *)((long)param_1 + 0x34)) || (0xffdc < *(uint *)(param_1 + 6))) {
            lVar7 = *param_1;
            *(undefined4 *)(lVar7 + 0x2c) = 0xffdc;
            *(undefined4 *)(lVar7 + 0x28) = 0x2a;
            lift_icall((void *)(*param_1), param_1);
          }
          if (4 < (int)param_1[0x25] - 8U) {
            lVar7 = *param_1;
            *(int *)(lVar7 + 0x2c) = (int)param_1[0x25];
            *(undefined4 *)(lVar7 + 0x28) = 0x10;
            lift_icall((void *)(*param_1), param_1);
          }
          iVar4 = (int)param_1[7];
          if (10 < iVar4) {
            lVar7 = *param_1;
            *(int *)(lVar7 + 0x2c) = iVar4;
            *(undefined4 *)(lVar7 + 0x28) = 0x1b;
            *(undefined4 *)(*param_1 + 0x30) = 10;
            lift_icall((void *)(*param_1), param_1);
            iVar4 = (int)param_1[7];
          }
          *(undefined4 *)(param_1 + 0x34) = 1;
          *(undefined4 *)((long)param_1 + 0x1a4) = 1;
          lVar7 = param_1[0x26];
          if (0 < iVar4) {
            iVar5 = 1;
            iVar12 = 0;
            iVar8 = 1;
            do {
              iVar9 = *(int *)(lVar7 + 8);
              iVar12 = iVar12 + 1;
              if ((3 < iVar9 - 1U) || (iVar10 = *(int *)(lVar7 + 0xc), 3 < iVar10 - 1U)) {
                puVar6 = (undefined8 *)*param_1;
                *(undefined4 *)(puVar6 + 5) = 0x13;
                lift_fcall((unsigned long)(*puVar6), param_1);
                iVar9 = *(int *)(lVar7 + 8);
                iVar10 = *(int *)(lVar7 + 0xc);
                iVar8 = (int)param_1[0x34];
                iVar5 = *(int *)((long)param_1 + 0x1a4);
                iVar4 = (int)param_1[7];
              }
              lVar7 = lVar7 + 0x60;
              if (iVar8 < iVar9) {
                iVar8 = iVar9;
              }
              if (iVar5 < iVar10) {
                iVar5 = iVar10;
              }
              *(int *)(param_1 + 0x34) = iVar8;
              *(int *)((long)param_1 + 0x1a4) = iVar5;
            } while (iVar12 < iVar4);
          }
          if (((int)param_1[0x27] == 0) &&
             ((*(int *)((long)param_1 + 0x13c) == 0 || ((int)param_1[0x38] == 0)))) {
            iVar8 = (int)param_1[0x44];
            if (iVar8 == 0x3f) {
              iVar12 = 8;
              *(undefined4 *)((long)param_1 + 0x22c) = 8;
              param_1[0x46] = *(long *)PTR_jpeg_natural_order_00bc1ef8;
              *(undefined4 *)(param_1 + 0x47) = 0x3f;
            }
            else {
              if (0x3f < iVar8) {
                if (iVar8 == 0x8f) {
                  iVar12 = 0xc;
                }
                else if (iVar8 < 0x90) {
                  if (iVar8 == 99) {
                    iVar12 = 10;
                  }
                  else if (iVar8 == 0x78) {
                    iVar12 = 0xb;
                  }
                  else {
                    if (iVar8 != 0x50) goto LAB_00985ba0;
                    iVar12 = 9;
                  }
                }
                else if (iVar8 == 0xc3) {
                  iVar12 = 0xe;
                }
                else if (iVar8 < 0xc4) {
                  iVar12 = 0xd;
                  if (iVar8 != 0xa8) {
LAB_00985ba0:
                    lVar7 = *param_1;
                    *(undefined4 *)(lVar7 + 0x2c) = *(undefined4 *)((long)param_1 + 0x21c);
                    *(undefined4 *)(lVar7 + 0x28) = 0x11;
                    *(int *)(*param_1 + 0x30) = (int)param_1[0x44];
                    *(undefined4 *)(*param_1 + 0x34) = *(undefined4 *)((long)param_1 + 0x224);
                    *(int *)(*param_1 + 0x38) = (int)param_1[0x45];
                    lift_icall((void *)(*param_1), param_1);
                    iVar12 = *(int *)((long)param_1 + 0x22c);
                    iVar4 = (int)param_1[7];
                    goto LAB_00985a18;
                  }
                }
                else if (iVar8 == 0xe0) {
                  iVar12 = 0xf;
                }
                else {
                  iVar12 = 0x10;
                  if (iVar8 != 0xff) goto LAB_00985ba0;
                }
                goto LAB_00985a00;
              }
              if (iVar8 == 0xf) {
                iVar12 = 4;
                *(undefined4 *)((long)param_1 + 0x22c) = 4;
                param_1[0x46] = *(long *)PTR_jpeg_natural_order4_00bc2410;
                *(undefined4 *)(param_1 + 0x47) = 0xf;
              }
              else if (iVar8 < 0x10) {
                if (iVar8 == 3) {
                  *(undefined4 *)((long)param_1 + 0x22c) = 2;
                  iVar12 = 2;
                  param_1[0x46] = *(long *)PTR_jpeg_natural_order2_00bc3ce8;
                  *(undefined4 *)(param_1 + 0x47) = 3;
                }
                else if (iVar8 == 8) {
                  iVar12 = 3;
                  *(undefined4 *)((long)param_1 + 0x22c) = 3;
                  param_1[0x46] = *(long *)PTR_jpeg_natural_order3_00bc1798;
                  *(undefined4 *)(param_1 + 0x47) = 8;
                }
                else {
                  if (iVar8 != 0) goto LAB_00985ba0;
                  *(undefined4 *)((long)param_1 + 0x22c) = 1;
                  param_1[0x46] = *(long *)PTR_jpeg_natural_order_00bc1ef8;
                  *(undefined4 *)(param_1 + 0x47) = 0;
                  iVar12 = 1;
                }
              }
              else if (iVar8 == 0x23) {
                iVar12 = 6;
                *(undefined4 *)((long)param_1 + 0x22c) = 6;
                param_1[0x46] = *(long *)PTR_jpeg_natural_order6_00bc0b70;
                *(undefined4 *)(param_1 + 0x47) = 0x23;
              }
              else if (iVar8 == 0x30) {
                iVar12 = 7;
                *(undefined4 *)((long)param_1 + 0x22c) = 7;
                param_1[0x46] = *(long *)PTR_jpeg_natural_order7_00bc4878;
                *(undefined4 *)(param_1 + 0x47) = 0x30;
              }
              else {
                if (iVar8 != 0x18) goto LAB_00985ba0;
                iVar12 = 5;
                *(undefined4 *)((long)param_1 + 0x22c) = 5;
                param_1[0x46] = *(long *)PTR_jpeg_natural_order5_00bbfe60;
                *(undefined4 *)(param_1 + 0x47) = 0x18;
              }
            }
          }
          else {
            iVar12 = 8;
LAB_00985a00:
            *(int *)((long)param_1 + 0x22c) = iVar12;
            param_1[0x46] = *(long *)PTR_jpeg_natural_order_00bc1ef8;
            *(undefined4 *)(param_1 + 0x47) = 0x3f;
          }
LAB_00985a18:
          *(int *)(param_1 + 0x35) = iVar12;
          *(int *)((long)param_1 + 0x1ac) = iVar12;
          if (0 < iVar4) {
            iVar4 = 0;
            lVar7 = param_1[0x26];
            while( true ) {
              *(int *)(lVar7 + 0x24) = iVar12;
              iVar4 = iVar4 + 1;
              *(undefined4 *)(lVar7 + 0x28) = *(undefined4 *)((long)param_1 + 0x22c);
              uVar2 = (decltype(uVar2))jdiv_round_up((ulong)*(uint *)(param_1 + 6) * (long)*(int *)(lVar7 + 8),
                                    (long)(iVar12 * (int)param_1[0x34]));
              *(undefined4 *)(lVar7 + 0x1c) = uVar2;
              uVar2 = (decltype(uVar2))jdiv_round_up((ulong)*(uint *)((long)param_1 + 0x34) *
                                    (long)*(int *)(lVar7 + 0xc),
                                    (long)(*(int *)((long)param_1 + 0x1a4) *
                                          *(int *)((long)param_1 + 0x22c)));
              *(undefined4 *)(lVar7 + 0x20) = uVar2;
              uVar2 = (decltype(uVar2))jdiv_round_up((ulong)*(uint *)(param_1 + 6) * (long)*(int *)(lVar7 + 8),
                                    (long)(int)param_1[0x34]);
              *(undefined4 *)(lVar7 + 0x2c) = uVar2;
              uVar2 = (decltype(uVar2))jdiv_round_up((ulong)*(uint *)((long)param_1 + 0x34) *
                                    (long)*(int *)(lVar7 + 0xc),
                                    (long)*(int *)((long)param_1 + 0x1a4));
              *(undefined4 *)(lVar7 + 0x30) = uVar2;
              *(undefined4 *)(lVar7 + 0x34) = 1;
              lVar1 = param_1[7];
              *(undefined8 *)(lVar7 + 0x50) = 0;
              if ((int)lVar1 <= iVar4) break;
              iVar12 = *(int *)((long)param_1 + 0x22c);
              lVar7 = lVar7 + 0x60;
            }
          }
          uVar2 = (decltype(uVar2))jdiv_round_up(*(undefined4 *)((long)param_1 + 0x34),
                                (long)(*(int *)((long)param_1 + 0x1a4) *
                                      *(int *)((long)param_1 + 0x22c)));
          *(undefined4 *)(param_1 + 0x36) = uVar2;
          iVar4 = (int)param_1[0x38];
          if ((iVar4 < (int)param_1[7]) || (*(int *)((long)param_1 + 0x13c) != 0)) {
            *(undefined4 *)(param_1[0x4c] + 0x20) = 1;
          }
          else {
            *(undefined4 *)(param_1[0x4c] + 0x20) = 0;
          }
        }
        else {
          iVar4 = (int)param_1[0x38];
        }
        if (iVar4 != 0) {
          *(undefined4 *)(lVar11 + 0x28) = 0;
          return 1;
        }
        *(undefined4 *)(lVar11 + 0x28) = 2;
      }
      if (*(int *)(lVar11 + 0x20) == 0) {
        puVar6 = (undefined8 *)*param_1;
        *(undefined4 *)(puVar6 + 5) = 0x24;
        lift_fcall((unsigned long)(*puVar6), param_1);
      }
    } while ((int)param_1[0x38] == 0);
    FUN_00985298((long *)(param_1));
    uVar3 = 1;
  }
  return uVar3;
}


static lift_fn_register lift_reg_FUN_00985774(0x885774UL, (void *)static_cast<undefined8 (*)(long *)>(&FUN_00985774));
