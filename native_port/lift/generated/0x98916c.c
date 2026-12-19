#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003dbf74(long *param_1,long param_2) LIFT_C_LABEL("FUN_003dbf74");
extern "C" void FUN_009867a0(long *param_1,char *param_2,uint param_3,long param_4) LIFT_C_LABEL("FUN_009867a0");
// FUN_0098916c @ 0x98916c

unsigned long FUN_0098916c(long *param_1) LIFT_C_LABEL("FUN_0098916c");
unsigned long FUN_0098916c(long *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined8 uVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  undefined1 *puVar7;
  char *pcVar8;
  ulong uVar9;
  long *plVar10;
  uint uVar11;
  ulong uVar12;
  char cStack_18;
  char cStack_17;
  char cStack_16;
  char cStack_15;
  char cStack_14;
  char cStack_13;
  char cStack_12;
  char cStack_11;
  char cStack_10;
  char cStack_f;
  char cStack_e;
  char cStack_d;
  char cStack_c;
  char cStack_b;
  long lStack_8;
  
  plVar10 = (long *)param_1[5];
  lVar5 = plVar10[1];
  lStack_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  puVar7 = (undefined1 *)*plVar10;
  if (lVar5 == 0) {
    iVar2 = lift_fcall((unsigned long)(plVar10[3]));
    if (iVar2 != 0) {
      puVar7 = (undefined1 *)*plVar10;
      lVar5 = plVar10[1];
      uVar1 = *puVar7;
      goto joined_r0x00989468;
    }
LAB_00989488:
    uVar3 = 0;
  }
  else {
    uVar1 = *puVar7;
joined_r0x00989468:
    lVar5 = lVar5 + -1;
    if (lVar5 == 0) {
      iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
      if (iVar2 == 0) goto LAB_00989488;
      puVar7 = (undefined1 *)*plVar10;
      lVar5 = plVar10[1];
    }
    else {
      puVar7 = (undefined1 *)(puVar7 + 1);
    }
    lVar6 = lVar5 + -1;
    pcVar8 = (char *)(puVar7 + 1);
    uVar9 = (ulong)CONCAT11(uVar1,*puVar7) - 2;
    if ((long)uVar9 < 0xe) {
      if ((long)uVar9 < 1) {
        uVar12 = 0;
      }
      else {
        uVar12 = uVar9 & 0xffffffff;
        if (lVar6 == 0) goto LAB_0098949c;
LAB_009891e8:
        cStack_18 = *pcVar8;
        lVar6 = lVar6 + -1;
        pcVar8 = (char *)(pcVar8 + 1);
        if ((int)uVar12 != 1) goto joined_r0x00989428;
      }
    }
    else {
      if (lVar6 == 0) {
        uVar12 = 0xe;
LAB_0098949c:
        iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
        if (iVar2 != 0) {
          pcVar8 = (char *)*plVar10;
          lVar6 = plVar10[1];
          goto LAB_009891e8;
        }
        goto LAB_00989488;
      }
      cStack_18 = puVar7[1];
      lVar6 = lVar5 + -2;
      pcVar8 = (char *)(puVar7 + 2);
      uVar12 = 0xe;
joined_r0x00989428:
      if (lVar6 == 0) {
        iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
        if (iVar2 == 0) goto LAB_00989488;
        pcVar8 = (char *)*plVar10;
        lVar6 = plVar10[1];
      }
      cStack_17 = *pcVar8;
      uVar11 = (uint)uVar12;
      lVar6 = lVar6 + -1;
      pcVar8 = (char *)(pcVar8 + 1);
      if (2 < uVar11) {
        if (lVar6 == 0) {
          iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
          if (iVar2 == 0) goto LAB_00989488;
          pcVar8 = (char *)*plVar10;
          lVar6 = plVar10[1];
        }
        cStack_16 = *pcVar8;
        lVar6 = lVar6 + -1;
        pcVar8 = (char *)(pcVar8 + 1);
        if (uVar11 != 3) {
          if (lVar6 == 0) {
            iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
            if (iVar2 == 0) goto LAB_00989488;
            pcVar8 = (char *)*plVar10;
            lVar6 = plVar10[1];
          }
          cStack_15 = *pcVar8;
          lVar6 = lVar6 + -1;
          pcVar8 = (char *)(pcVar8 + 1);
          if (uVar11 != 4) {
            if (lVar6 == 0) {
              iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
              if (iVar2 == 0) goto LAB_00989488;
              pcVar8 = (char *)*plVar10;
              lVar6 = plVar10[1];
            }
            cStack_14 = *pcVar8;
            lVar6 = lVar6 + -1;
            pcVar8 = (char *)(pcVar8 + 1);
            if (uVar11 != 5) {
              if (lVar6 == 0) {
                iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                if (iVar2 == 0) goto LAB_00989488;
                pcVar8 = (char *)*plVar10;
                lVar6 = plVar10[1];
              }
              cStack_13 = *pcVar8;
              lVar6 = lVar6 + -1;
              pcVar8 = (char *)(pcVar8 + 1);
              if (uVar11 != 6) {
                if (lVar6 == 0) {
                  iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                  if (iVar2 == 0) goto LAB_00989488;
                  pcVar8 = (char *)*plVar10;
                  lVar6 = plVar10[1];
                }
                cStack_12 = *pcVar8;
                lVar6 = lVar6 + -1;
                pcVar8 = (char *)(pcVar8 + 1);
                if (uVar11 != 7) {
                  if (lVar6 == 0) {
                    iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                    if (iVar2 == 0) goto LAB_00989488;
                    pcVar8 = (char *)*plVar10;
                    lVar6 = plVar10[1];
                  }
                  cStack_11 = *pcVar8;
                  lVar6 = lVar6 + -1;
                  pcVar8 = (char *)(pcVar8 + 1);
                  if (uVar11 != 8) {
                    if (lVar6 == 0) {
                      iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                      if (iVar2 == 0) goto LAB_00989488;
                      pcVar8 = (char *)*plVar10;
                      lVar6 = plVar10[1];
                    }
                    cStack_10 = *pcVar8;
                    lVar6 = lVar6 + -1;
                    pcVar8 = (char *)(pcVar8 + 1);
                    if (uVar11 != 9) {
                      if (lVar6 == 0) {
                        iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                        if (iVar2 == 0) goto LAB_00989488;
                        pcVar8 = (char *)*plVar10;
                        lVar6 = plVar10[1];
                      }
                      cStack_f = *pcVar8;
                      lVar6 = lVar6 + -1;
                      pcVar8 = (char *)(pcVar8 + 1);
                      if (uVar11 != 10) {
                        if (lVar6 == 0) {
                          iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                          if (iVar2 == 0) goto LAB_00989488;
                          pcVar8 = (char *)*plVar10;
                          lVar6 = plVar10[1];
                        }
                        cStack_e = *pcVar8;
                        lVar6 = lVar6 + -1;
                        pcVar8 = (char *)(pcVar8 + 1);
                        if (uVar11 != 0xb) {
                          if (lVar6 == 0) {
                            iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                            if (iVar2 == 0) goto LAB_00989488;
                            pcVar8 = (char *)*plVar10;
                            lVar6 = plVar10[1];
                          }
                          cStack_d = *pcVar8;
                          lVar6 = lVar6 + -1;
                          pcVar8 = (char *)(pcVar8 + 1);
                          if (uVar11 != 0xc) {
                            if (lVar6 == 0) {
                              iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                              if (iVar2 == 0) goto LAB_00989488;
                              pcVar8 = (char *)*plVar10;
                              lVar6 = plVar10[1];
                            }
                            cStack_c = *pcVar8;
                            lVar6 = lVar6 + -1;
                            pcVar8 = (char *)(pcVar8 + 1);
                            if (uVar11 == 0xe) {
                              if (lVar6 == 0) {
                                iVar2 = lift_fcall((unsigned long)(plVar10[3]), param_1);
                                if (iVar2 == 0) goto LAB_00989488;
                                pcVar8 = (char *)*plVar10;
                                lVar6 = plVar10[1];
                              }
                              cStack_b = *pcVar8;
                              lVar6 = lVar6 + -1;
                              pcVar8 = (char *)(pcVar8 + 1);
                            }
                            else {
                              uVar12 = 0xd;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    iVar2 = *(int *)((long)param_1 + 0x23c);
    lVar5 = uVar9 - uVar12;
    if (iVar2 == 0xe0) {
      FUN_009867a0((long *)(param_1), (char *)(&cStack_18), (uint)(uVar12), (long)(lVar5));
    }
    else if (iVar2 == 0xee) {
      if (((((uint)uVar12 < 0xc) || (cStack_18 != 'A')) || (cStack_17 != 'd')) ||
         (((cStack_16 != 'o' || (cStack_15 != 'b')) || (cStack_14 != 'e')))) {
        lVar4 = *param_1;
        *(uint *)(lVar4 + 0x2c) = (uint)uVar12 + (int)lVar5;
        *(undefined4 *)(lVar4 + 0x28) = 0x50;
        lift_icall((void *)(*param_1 + 8), param_1,1);
      }
      else {
        FUN_003dbf74((long *)(param_1), (long)(&cStack_18));
      }
    }
    else {
      lVar4 = *param_1;
      *(int *)(lVar4 + 0x2c) = iVar2;
      *(undefined4 *)(lVar4 + 0x28) = 0x46;
      lift_icall((void *)(*param_1), param_1);
    }
    *plVar10 = (long)pcVar8;
    plVar10[1] = lVar6;
    if (lVar5 < 1) {
      uVar3 = 1;
    }
    else {
      lift_icall((void *)(param_1[5] + 0x20), param_1,lVar5);
      uVar3 = 1;
    }
  }
  if (lStack_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}


static lift_fn_register lift_reg_FUN_0098916c(0x88916cUL, (void *)static_cast<unsigned long (*)(long *)>(&FUN_0098916c));
