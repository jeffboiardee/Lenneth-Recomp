#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_core_output_dimensions @ 0x985d4c

void lift_c_jpeg_core_output_dimensions(long param_1) LIFT_C_LABEL("jpeg_core_output_dimensions");
void lift_c_jpeg_core_output_dimensions(long param_1)

{
  long lVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 uVar6;
  long lVar7;
  long lVar8;
  
  iVar2 = *(int *)(param_1 + 0x22c);
  uVar5 = *(uint *)(param_1 + 0x48);
  uVar3 = iVar2 * *(int *)(param_1 + 0x44);
  if (uVar5 < uVar3) {
    if (uVar5 * 2 < uVar3) {
      if (uVar5 * 3 < uVar3) {
        if (uVar5 * 4 < uVar3) {
          if (uVar5 * 5 < uVar3) {
            if (uVar5 * 6 < uVar3) {
              if (uVar5 * 7 < uVar3) {
                if (uVar5 * 8 < uVar3) {
                  if (uVar5 * 9 < uVar3) {
                    if (uVar5 * 10 < uVar3) {
                      if (uVar5 * 0xb < uVar3) {
                        if (uVar3 <= uVar5 * 0xc) {
                          uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 0xc,(long)iVar2);
                          *(undefined4 *)(param_1 + 0x88) = uVar4;
                          uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 0xc,
                                                (long)*(int *)(param_1 + 0x22c));
                          *(undefined4 *)(param_1 + 0x8c) = uVar4;
                          *(undefined4 *)(param_1 + 0x1a8) = 0xc;
                          uVar4 = 0xc;
                          *(undefined4 *)(param_1 + 0x1ac) = 0xc;
                          goto LAB_00985e94;
                        }
                        if (uVar5 * 0xd < uVar3) {
                          if (uVar5 * 0xe < uVar3) {
                            if (uVar5 * 0xf < uVar3) {
                              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) << 4,
                                                    (long)iVar2);
                              *(undefined4 *)(param_1 + 0x88) = uVar4;
                              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) << 4,
                                                    (long)*(int *)(param_1 + 0x22c));
                              *(undefined4 *)(param_1 + 0x8c) = uVar4;
                              *(undefined4 *)(param_1 + 0x1a8) = 0x10;
                              uVar4 = 0x10;
                              *(undefined4 *)(param_1 + 0x1ac) = 0x10;
                            }
                            else {
                              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 0xf,
                                                    (long)iVar2);
                              *(undefined4 *)(param_1 + 0x88) = uVar4;
                              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 0xf,
                                                    (long)*(int *)(param_1 + 0x22c));
                              *(undefined4 *)(param_1 + 0x8c) = uVar4;
                              *(undefined4 *)(param_1 + 0x1a8) = 0xf;
                              uVar4 = 0xf;
                              *(undefined4 *)(param_1 + 0x1ac) = 0xf;
                            }
                          }
                          else {
                            uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 0xe,(long)iVar2
                                                 );
                            *(undefined4 *)(param_1 + 0x88) = uVar4;
                            uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 0xe,
                                                  (long)*(int *)(param_1 + 0x22c));
                            *(undefined4 *)(param_1 + 0x8c) = uVar4;
                            *(undefined4 *)(param_1 + 0x1a8) = 0xe;
                            uVar4 = 0xe;
                            *(undefined4 *)(param_1 + 0x1ac) = 0xe;
                          }
                          goto LAB_00985e94;
                        }
                        uVar5 = *(uint *)(param_1 + 0x30);
                        lVar7 = 0xd;
                      }
                      else {
                        uVar5 = *(uint *)(param_1 + 0x30);
                        lVar7 = 0xb;
                      }
                      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)uVar5 * lVar7,(long)iVar2);
                      *(undefined4 *)(param_1 + 0x88) = uVar4;
                      uVar6 = (decltype(uVar6))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * lVar7,
                                            (long)*(int *)(param_1 + 0x22c));
                      uVar4 = (undefined4)lVar7;
                      *(undefined4 *)(param_1 + 0x1a8) = uVar4;
                      *(undefined4 *)(param_1 + 0x8c) = uVar6;
                      *(undefined4 *)(param_1 + 0x1ac) = uVar4;
                    }
                    else {
                      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 10,(long)iVar2);
                      *(undefined4 *)(param_1 + 0x88) = uVar4;
                      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 10,
                                            (long)*(int *)(param_1 + 0x22c));
                      *(undefined4 *)(param_1 + 0x8c) = uVar4;
                      *(undefined4 *)(param_1 + 0x1a8) = 10;
                      uVar4 = 10;
                      *(undefined4 *)(param_1 + 0x1ac) = 10;
                    }
                  }
                  else {
                    uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 9,(long)iVar2);
                    *(undefined4 *)(param_1 + 0x88) = uVar4;
                    uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 9,
                                          (long)*(int *)(param_1 + 0x22c));
                    *(undefined4 *)(param_1 + 0x8c) = uVar4;
                    *(undefined4 *)(param_1 + 0x1a8) = 9;
                    uVar4 = 9;
                    *(undefined4 *)(param_1 + 0x1ac) = 9;
                  }
                }
                else {
                  uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) << 3,(long)iVar2);
                  *(undefined4 *)(param_1 + 0x88) = uVar4;
                  uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) << 3,
                                        (long)*(int *)(param_1 + 0x22c));
                  *(undefined4 *)(param_1 + 0x8c) = uVar4;
                  *(undefined4 *)(param_1 + 0x1a8) = 8;
                  uVar4 = 8;
                  *(undefined4 *)(param_1 + 0x1ac) = 8;
                }
              }
              else {
                uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 7,(long)iVar2);
                *(undefined4 *)(param_1 + 0x88) = uVar4;
                uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 7,
                                      (long)*(int *)(param_1 + 0x22c));
                *(undefined4 *)(param_1 + 0x8c) = uVar4;
                *(undefined4 *)(param_1 + 0x1a8) = 7;
                uVar4 = 7;
                *(undefined4 *)(param_1 + 0x1ac) = 7;
              }
            }
            else {
              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 6,(long)iVar2);
              *(undefined4 *)(param_1 + 0x88) = uVar4;
              uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 6,
                                    (long)*(int *)(param_1 + 0x22c));
              *(undefined4 *)(param_1 + 0x8c) = uVar4;
              *(undefined4 *)(param_1 + 0x1a8) = 6;
              uVar4 = 6;
              *(undefined4 *)(param_1 + 0x1ac) = 6;
            }
          }
          else {
            uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 5,(long)iVar2);
            *(undefined4 *)(param_1 + 0x88) = uVar4;
            uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 5,
                                  (long)*(int *)(param_1 + 0x22c));
            *(undefined4 *)(param_1 + 0x8c) = uVar4;
            *(undefined4 *)(param_1 + 0x1a8) = 5;
            uVar4 = 5;
            *(undefined4 *)(param_1 + 0x1ac) = 5;
          }
        }
        else {
          uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) << 2,(long)iVar2);
          *(undefined4 *)(param_1 + 0x88) = uVar4;
          uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) << 2,
                                (long)*(int *)(param_1 + 0x22c));
          *(undefined4 *)(param_1 + 0x8c) = uVar4;
          *(undefined4 *)(param_1 + 0x1a8) = 4;
          uVar4 = 4;
          *(undefined4 *)(param_1 + 0x1ac) = 4;
        }
      }
      else {
        uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) * 3,(long)iVar2);
        *(undefined4 *)(param_1 + 0x88) = uVar4;
        uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) * 3,(long)*(int *)(param_1 + 0x22c));
        *(undefined4 *)(param_1 + 0x8c) = uVar4;
        *(undefined4 *)(param_1 + 0x1a8) = 3;
        uVar4 = 3;
        *(undefined4 *)(param_1 + 0x1ac) = 3;
      }
    }
    else {
      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x30) << 1,(long)iVar2);
      *(undefined4 *)(param_1 + 0x88) = uVar4;
      uVar4 = (decltype(uVar4))jdiv_round_up((ulong)*(uint *)(param_1 + 0x34) << 1,(long)*(int *)(param_1 + 0x22c));
      *(undefined4 *)(param_1 + 0x8c) = uVar4;
      *(undefined4 *)(param_1 + 0x1a8) = 2;
      uVar4 = 2;
      *(undefined4 *)(param_1 + 0x1ac) = 2;
    }
  }
  else {
    uVar4 = (decltype(uVar4))jdiv_round_up(*(undefined4 *)(param_1 + 0x30),(long)iVar2);
    *(undefined4 *)(param_1 + 0x88) = uVar4;
    uVar4 = (decltype(uVar4))jdiv_round_up(*(undefined4 *)(param_1 + 0x34),(long)*(int *)(param_1 + 0x22c));
    *(undefined4 *)(param_1 + 0x8c) = uVar4;
    *(undefined4 *)(param_1 + 0x1a8) = 1;
    uVar4 = 1;
    *(undefined4 *)(param_1 + 0x1ac) = 1;
  }
LAB_00985e94:
  iVar2 = *(int *)(param_1 + 0x38);
  lVar7 = *(long *)(param_1 + 0x130);
  if (0 < iVar2) {
    lVar8 = lVar7;
    do {
      *(undefined4 *)(lVar8 + 0x24) = uVar4;
      lVar1 = lVar8 + 0x60;
      *(undefined4 *)(lVar8 + 0x28) = uVar4;
      lVar8 = lVar1;
    } while (lVar1 != lVar7 + ((ulong)(iVar2 - 1) + 1) * 0x60);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_core_output_dimensions_885d4c(0x885d4cUL, (void *)static_cast<void (*)(long)>(&lift_c_jpeg_core_output_dimensions));
