#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" int FUN_0084949c(long *param_1,long *param_2,long *param_3,long *param_4) LIFT_C_LABEL("FUN_0084949c");
extern "C" bool FUN_008495d8(long *param_1,long *param_2) LIFT_C_LABEL("FUN_008495d8");
// FUN_00848e64 @ 0x848e64

void FUN_00848e64(long *param_1,long *param_2) LIFT_C_LABEL("FUN_00848e64");
void FUN_00848e64(long *param_1,long *param_2)

{
  long *plVar1;
  int iVar2;
  int iVar3;
  ulong uVar4;
  ulong uVar5;
  long *plVar6;
  long *plVar7;
  long lVar8;
  long *plVar9;
  long lVar10;
  long lVar11;
  long *plVar12;
  long lVar13;
  long *plVar14;
  
LAB_00848e88:
  plVar9 = (long *)(param_2 + -1);
  plVar12 = (long *)(param_1);
LAB_00848e94:
  param_1 = plVar12;
  lVar10 = (long)param_2 - (long)param_1;
  uVar5 = lVar10 >> 3;
  switch(uVar5) {
  case 0:
  case 1:
    goto switchD_0084922c_caseD_0;
  case 2:
    lVar10 = *param_1;
    if (*(int *)(param_2[-1] + 100) < *(int *)(lVar10 + 100)) {
      *param_1 = param_2[-1];
      param_2[-1] = lVar10;
      return;
    }
    return;
  case 3:
    lVar10 = *param_1;
    lVar11 = param_1[1];
    lVar13 = param_2[-1];
    iVar3 = *(int *)(lVar11 + 100);
    if (iVar3 < *(int *)(lVar10 + 100)) {
      if (*(int *)(lVar13 + 100) < iVar3) {
        *param_1 = lVar13;
      }
      else {
        *param_1 = lVar11;
        param_1[1] = lVar10;
        if (*(int *)(lVar10 + 100) <= *(int *)(param_2[-1] + 100)) {
          return;
        }
        param_1[1] = param_2[-1];
      }
      param_2[-1] = lVar10;
      return;
    }
    if (iVar3 <= *(int *)(lVar13 + 100)) {
      return;
    }
    param_1[1] = lVar13;
    param_2[-1] = lVar11;
    lVar10 = *param_1;
    if (*(int *)(param_1[1] + 100) < *(int *)(lVar10 + 100)) {
      *param_1 = param_1[1];
      param_1[1] = lVar10;
      return;
    }
    return;
  case 4:
    FUN_0084949c((long *)(param_1), (long *)(param_1 + 1), (long *)(param_1 + 2), (long *)(plVar9));
    return;
  case 5:
    plVar12 = (long *)(param_1 + 2);
    plVar9 = (long *)(param_1 + 3);
    FUN_0084949c((long *)(param_1), (long *)(param_1 + 1), (long *)(plVar12), (long *)(plVar9));
    lVar10 = param_1[3];
    if (*(int *)(lVar10 + 100) <= *(int *)(param_2[-1] + 100)) {
      return;
    }
    *plVar9 = param_2[-1];
    param_2[-1] = lVar10;
    lVar10 = *plVar9;
    lVar11 = *plVar12;
    if (*(int *)(lVar11 + 100) <= *(int *)(lVar10 + 100)) {
      return;
    }
    *plVar12 = lVar10;
    *plVar9 = lVar11;
    lVar11 = param_1[1];
    if (*(int *)(lVar11 + 100) <= *(int *)(lVar10 + 100)) {
      return;
    }
    lVar13 = *param_1;
    param_1[1] = lVar10;
    param_1[2] = lVar11;
    if (*(int *)(lVar10 + 100) < *(int *)(lVar13 + 100)) {
      *param_1 = lVar10;
      param_1[1] = lVar13;
      return;
    }
    return;
  default:
    if (0xf7 < lVar10) {
      uVar4 = uVar5;
      if ((long)uVar5 < 0) {
        uVar4 = uVar5 + 1;
      }
      plVar12 = (long *)((long)param_1 + (uVar4 & 0x3ffffffffffffffe) * 4);
      if (lVar10 < 0x1f39) {
        lVar11 = *plVar12;
        lVar10 = *param_1;
        lVar13 = *plVar9;
        iVar3 = *(int *)(lVar11 + 100);
        if (iVar3 < *(int *)(lVar10 + 100)) {
          if (*(int *)(lVar13 + 100) < iVar3) {
            *param_1 = lVar13;
            *plVar9 = lVar10;
            iVar3 = 1;
          }
          else {
            *param_1 = lVar11;
            *plVar12 = lVar10;
            if (*(int *)(*plVar9 + 100) < *(int *)(lVar10 + 100)) {
              *plVar12 = *plVar9;
              *plVar9 = lVar10;
              goto LAB_0084901c;
            }
LAB_0084902c:
            iVar3 = 1;
          }
        }
        else if (*(int *)(lVar13 + 100) < iVar3) {
          *plVar12 = lVar13;
          *plVar9 = lVar11;
          lVar10 = *param_1;
          if (*(int *)(lVar10 + 100) <= *(int *)(*plVar12 + 100)) goto LAB_0084902c;
          *param_1 = *plVar12;
          *plVar12 = lVar10;
LAB_0084901c:
          iVar3 = 2;
        }
        else {
          iVar3 = 0;
        }
      }
      else {
        uVar4 = uVar5 + 3;
        if (-1 < (long)uVar5) {
          uVar4 = uVar5;
        }
        lVar10 = (uVar4 & 0x7ffffffffffffffc) * 2;
        plVar7 = (long *)((long)param_1 + lVar10);
        plVar6 = (long *)((long)plVar12 + lVar10);
        iVar3 = FUN_0084949c((long *)(param_1), (long *)(plVar7), (long *)(plVar12), (long *)(plVar6));
        lVar10 = *plVar6;
        if (*(int *)(*plVar9 + 100) < *(int *)(lVar10 + 100)) {
          *plVar6 = *plVar9;
          *plVar9 = lVar10;
          lVar10 = *plVar12;
          if (*(int *)(*plVar6 + 100) < *(int *)(lVar10 + 100)) {
            *plVar12 = *plVar6;
            *plVar6 = lVar10;
            lVar10 = *plVar7;
            if (*(int *)(*plVar12 + 100) < *(int *)(lVar10 + 100)) {
              *plVar7 = *plVar12;
              *plVar12 = lVar10;
              lVar10 = *param_1;
              if (*(int *)(*plVar7 + 100) < *(int *)(lVar10 + 100)) {
                *param_1 = *plVar7;
                *plVar7 = lVar10;
                iVar3 = iVar3 + 4;
              }
              else {
                iVar3 = iVar3 + 3;
              }
            }
            else {
              iVar3 = iVar3 + 2;
            }
          }
          else {
            iVar3 = iVar3 + 1;
          }
        }
      }
      lVar10 = *param_1;
      iVar2 = *(int *)(lVar10 + 100);
      if (*(int *)(*plVar12 + 100) <= iVar2) break;
      plVar6 = (long *)(plVar9);
      goto LAB_00849088;
    }
    lVar10 = *param_1;
    lVar11 = param_1[1];
    lVar13 = param_1[2];
    iVar3 = *(int *)(lVar11 + 100);
    if (iVar3 < *(int *)(lVar10 + 100)) {
      if (*(int *)(lVar13 + 100) < iVar3) {
        *param_1 = lVar13;
      }
      else {
        *param_1 = lVar11;
        param_1[1] = lVar10;
        if (*(int *)(lVar10 + 100) <= *(int *)(lVar13 + 100)) goto LAB_008492c8;
        param_1[1] = lVar13;
      }
      param_1[2] = lVar10;
      lVar11 = lVar10;
    }
    else if (*(int *)(lVar13 + 100) < iVar3) {
      param_1[1] = lVar13;
      param_1[2] = lVar11;
      if (*(int *)(lVar13 + 100) < *(int *)(lVar10 + 100)) {
        *param_1 = lVar13;
        param_1[1] = lVar10;
      }
    }
    else {
LAB_008492c8:
      lVar11 = lVar13;
    }
    if (param_1 + 3 == param_2) {
      return;
    }
    lVar10 = 0;
    plVar12 = (long *)(param_1 + 3);
    goto LAB_008492dc;
  }
  plVar7 = (long *)(param_2 + -2);
  while (plVar6 = plVar7, param_1 != plVar6) {
    plVar7 = (long *)(plVar6 + -1);
    if (*(int *)(*plVar6 + 100) < *(int *)(*plVar12 + 100)) goto code_r0x0084907c;
  }
  plVar7 = (long *)(param_1 + 1);
  if (*(int *)(*plVar9 + 100) <= iVar2) {
    if (plVar7 == plVar9) {
      return;
    }
    plVar7 = (long *)(param_1 + 2);
    while (lVar10 = plVar7[-1], *(int *)(lVar10 + 100) <= iVar2) {
      plVar7 = (long *)(plVar7 + 1);
      if (param_2 == plVar7) {
        return;
      }
    }
    plVar7[-1] = *plVar9;
    *plVar9 = lVar10;
  }
  if (plVar7 == plVar9) {
    return;
  }
  plVar6 = (long *)(plVar9);
  while( true ) {
    do {
      plVar12 = (long *)(plVar7);
      plVar7 = (long *)(plVar12 + 1);
      lVar10 = *plVar12;
    } while (*(int *)(lVar10 + 100) <= *(int *)(*param_1 + 100));
    do {
      plVar6 = (long *)(plVar6 + -1);
    } while (*(int *)(*param_1 + 100) < *(int *)(*plVar6 + 100));
    if (plVar6 <= plVar12) break;
    *plVar12 = *plVar6;
    *plVar6 = lVar10;
  }
  goto LAB_00848e94;
code_r0x0084907c:
  *param_1 = *plVar6;
  *plVar6 = lVar10;
  iVar3 = iVar3 + 1;
LAB_00849088:
  plVar7 = (long *)(param_1 + 1);
  plVar14 = (long *)(plVar7);
  if (plVar7 < plVar6) {
    while( true ) {
      plVar7 = (long *)(plVar14 + -1);
      do {
        plVar14 = (long *)(plVar7);
        plVar7 = (long *)(plVar14 + 1);
        lVar10 = *plVar7;
      } while (*(int *)(lVar10 + 100) < *(int *)(*plVar12 + 100));
      plVar14 = (long *)(plVar14 + 2);
      do {
        plVar6 = (long *)(plVar6 + -1);
      } while (*(int *)(*plVar12 + 100) <= *(int *)(*plVar6 + 100));
      if (plVar6 < plVar7) break;
      *plVar7 = *plVar6;
      *plVar6 = lVar10;
      iVar3 = iVar3 + 1;
      plVar1 = (long *)(plVar6);
      if (plVar12 != plVar7) {
        plVar1 = (long *)(plVar12);
      }
      plVar12 = (long *)(plVar1);
    }
  }
  if (plVar7 != plVar12) {
    lVar10 = *plVar7;
    if (*(int *)(*plVar12 + 100) < *(int *)(lVar10 + 100)) {
      iVar3 = iVar3 + 1;
      *plVar7 = *plVar12;
      *plVar12 = lVar10;
    }
  }
  if (iVar3 == 0) {
    uVar5 = (decltype(uVar5))FUN_008495d8((long *)(param_1), (long *)(plVar7));
    uVar4 = (decltype(uVar4))FUN_008495d8((long *)(plVar7 + 1), (long *)(param_2));
    if ((uVar4 & 1) != 0) goto LAB_0084920c;
    plVar12 = (long *)(plVar7 + 1);
    if ((uVar5 & 1) != 0) goto LAB_00848e94;
  }
  if ((long)param_2 - (long)plVar7 <= (long)plVar7 - (long)param_1) {
    FUN_00848e64(plVar7 + 1,param_2);
    param_2 = plVar7;
    goto LAB_00848e88;
  }
  FUN_00848e64(param_1,plVar7);
  plVar12 = (long *)(plVar7 + 1);
  goto LAB_00848e94;
LAB_0084920c:
  param_2 = plVar7;
  if ((uVar5 & 1) != 0) {
    return;
  }
  goto LAB_00848e88;
LAB_008492dc:
  lVar13 = *plVar12;
  if (*(int *)(lVar13 + 100) < *(int *)(lVar11 + 100)) {
    lVar11 = lVar10;
    do {
      lVar8 = lVar11;
      *(undefined8 *)((long)param_1 + lVar8 + 0x18) = *(undefined8 *)((long)param_1 + lVar8 + 0x10);
      if (lVar8 == -0x10) {
        plVar9 = (long *)(param_1);
        goto LAB_00849330;
      }
      lVar11 = lVar8 + -8;
    } while (*(int *)(lVar13 + 100) < *(int *)(*(long *)((long)param_1 + lVar8 + 8) + 100));
    plVar9 = (long *)((long)param_1 + lVar8 + 0x10);
LAB_00849330:
    *plVar9 = lVar13;
  }
  if (plVar12 + 1 == param_2) {
switchD_0084922c_caseD_0:
    return;
  }
  lVar11 = *plVar12;
  lVar10 = lVar10 + 8;
  plVar12 = (long *)(plVar12 + 1);
  goto LAB_008492dc;
}


static lift_fn_register lift_reg_FUN_00848e64(0x748e64UL, (void *)static_cast<void (*)(long *, long *)>(&FUN_00848e64));
