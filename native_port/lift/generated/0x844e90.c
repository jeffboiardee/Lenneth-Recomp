#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" int FUN_00845388(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5) LIFT_C_LABEL("FUN_00845388");
extern "C" bool FUN_00845510(float *param_1,float *param_2) LIFT_C_LABEL("FUN_00845510");
// FUN_00844e90 @ 0x844e90

void FUN_00844e90(float *param_1,float *param_2) LIFT_C_LABEL("FUN_00844e90");
void FUN_00844e90(float *param_1,float *param_2)

{
  float *pfVar1;
  long lVar2;
  int iVar3;
  ulong uVar4;
  ulong uVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  long lVar9;
  long lVar10;
  float *pfVar11;
  float *pfVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
LAB_00844eb0:
  pfVar11 = (float *)(param_2 + -1);
  pfVar8 = (float *)(param_1);
LAB_00844ebc:
  param_1 = pfVar8;
  lVar9 = (long)param_2 - (long)param_1;
  uVar5 = lVar9 >> 2;
  switch(uVar5) {
  case 0:
  case 1:
    goto switchD_00845160_caseD_0;
  case 2:
    fVar13 = *param_1;
    if (param_2[-1] < fVar13) {
      *param_1 = param_2[-1];
      param_2[-1] = fVar13;
      return;
    }
    return;
  case 3:
    fVar13 = *param_1;
    fVar15 = param_1[1];
    fVar14 = param_2[-1];
    if (fVar13 <= fVar15) {
      if (fVar15 <= fVar14) {
        return;
      }
      param_1[1] = fVar14;
      param_2[-1] = fVar15;
      fVar13 = *param_1;
      if (param_1[1] < fVar13) {
        *param_1 = param_1[1];
        param_1[1] = fVar13;
        return;
      }
      return;
    }
    if (fVar14 < fVar15) {
      *param_1 = fVar14;
      param_2[-1] = fVar13;
      return;
    }
    *param_1 = fVar15;
    param_1[1] = fVar13;
    if (param_2[-1] < fVar13) {
      param_1[1] = param_2[-1];
      param_2[-1] = fVar13;
      return;
    }
    return;
  case 4:
    fVar15 = *param_1;
    fVar13 = param_1[1];
    fVar14 = param_1[2];
    if (fVar15 <= fVar13) {
      if (fVar14 < fVar13) {
        param_1[1] = fVar14;
        param_1[2] = fVar13;
        if (fVar14 < fVar15) {
          *param_1 = fVar14;
          param_1[1] = fVar15;
        }
        goto LAB_0084533c;
      }
LAB_00845338:
      fVar13 = fVar14;
    }
    else {
      if (fVar13 <= fVar14) {
        *param_1 = fVar13;
        param_1[1] = fVar15;
        if (fVar15 <= fVar14) goto LAB_00845338;
        param_1[1] = fVar14;
      }
      else {
        *param_1 = fVar14;
      }
      param_1[2] = fVar15;
      fVar13 = fVar15;
    }
LAB_0084533c:
    if (fVar13 <= param_2[-1]) {
      return;
    }
    param_1[2] = param_2[-1];
    param_2[-1] = fVar13;
    fVar15 = param_1[1];
    fVar13 = param_1[2];
    if (fVar13 < fVar15) {
      fVar14 = *param_1;
      param_1[1] = fVar13;
      param_1[2] = fVar15;
      if (fVar13 < fVar14) {
        *param_1 = fVar13;
        param_1[1] = fVar14;
        return;
      }
      return;
    }
    return;
  case 5:
    FUN_00845388((float *)(param_1), (float *)(param_1 + 1), (float *)(param_1 + 2), (float *)(param_1 + 3), (float *)(pfVar11));
    return;
  default:
    if (0x7b < lVar9) {
      uVar4 = uVar5;
      if ((long)uVar5 < 0) {
        uVar4 = uVar5 + 1;
      }
      pfVar8 = (float *)((long)param_1 + (uVar4 & 0x7ffffffffffffffe) * 2);
      if (lVar9 < 0xf9d) {
        fVar15 = *pfVar8;
        fVar13 = *param_1;
        fVar14 = *pfVar11;
        if (fVar13 <= fVar15) {
          if (fVar15 <= fVar14) {
            iVar3 = 0;
          }
          else {
            *pfVar8 = fVar14;
            *pfVar11 = fVar15;
            fVar13 = *param_1;
            if (fVar13 <= *pfVar8) goto LAB_008450dc;
            *param_1 = *pfVar8;
            *pfVar8 = fVar13;
LAB_008450cc:
            iVar3 = 2;
          }
        }
        else if (fVar15 <= fVar14) {
          *param_1 = fVar15;
          *pfVar8 = fVar13;
          if (*pfVar11 < fVar13) {
            *pfVar8 = *pfVar11;
            *pfVar11 = fVar13;
            goto LAB_008450cc;
          }
LAB_008450dc:
          iVar3 = 1;
        }
        else {
          *param_1 = fVar14;
          *pfVar11 = fVar13;
          iVar3 = 1;
        }
      }
      else {
        uVar4 = uVar5 + 3;
        if (-1 < (long)uVar5) {
          uVar4 = uVar5;
        }
        iVar3 = FUN_00845388((float *)(param_1), (float *)((long)param_1 + (uVar4 & 0xfffffffffffffffc)), (float *)(pfVar8), (float *)((long)pfVar8 + (uVar4 & 0xfffffffffffffffc)), (float *)(pfVar11));
      }
      fVar13 = *param_1;
      if (*pfVar8 <= fVar13) break;
      pfVar6 = (float *)(pfVar11);
      goto LAB_00844f84;
    }
    fVar15 = *param_1;
    fVar13 = param_1[1];
    fVar14 = param_1[2];
    if (fVar15 <= fVar13) {
      if (fVar13 <= fVar14) {
LAB_008451d8:
        fVar13 = fVar14;
      }
      else {
        param_1[1] = fVar14;
        param_1[2] = fVar13;
        if (fVar14 < fVar15) {
          *param_1 = fVar14;
          param_1[1] = fVar15;
        }
      }
    }
    else {
      if (fVar13 <= fVar14) {
        *param_1 = fVar13;
        param_1[1] = fVar15;
        if (fVar15 <= fVar14) goto LAB_008451d8;
        param_1[1] = fVar14;
      }
      else {
        *param_1 = fVar14;
      }
      param_1[2] = fVar15;
      fVar13 = fVar15;
    }
    if (param_1 + 3 == param_2) {
      return;
    }
    lVar9 = 0;
    pfVar8 = (float *)(param_1 + 3);
    goto LAB_008451ec;
  }
  pfVar7 = (float *)(param_2 + -2);
  while (pfVar6 = pfVar7, param_1 != pfVar6) {
    pfVar7 = (float *)(pfVar6 + -1);
    if (*pfVar6 < *pfVar8) goto code_r0x00844f78;
  }
  pfVar7 = (float *)(param_1 + 1);
  if (*pfVar11 <= fVar13) {
    if (pfVar7 == pfVar11) {
      return;
    }
    pfVar7 = (float *)(param_1 + 2);
    while (fVar15 = pfVar7[-1], fVar15 <= fVar13) {
      pfVar7 = (float *)(pfVar7 + 1);
      if (param_2 == pfVar7) {
        return;
      }
    }
    pfVar7[-1] = *pfVar11;
    *pfVar11 = fVar15;
  }
  if (pfVar7 == pfVar11) {
    return;
  }
  pfVar6 = (float *)(pfVar11);
  while( true ) {
    do {
      pfVar8 = (float *)(pfVar7);
      pfVar7 = (float *)(pfVar8 + 1);
      fVar13 = *pfVar8;
    } while (fVar13 <= *param_1);
    do {
      pfVar6 = (float *)(pfVar6 + -1);
    } while (*param_1 < *pfVar6);
    if (pfVar6 <= pfVar8) break;
    *pfVar8 = *pfVar6;
    *pfVar6 = fVar13;
  }
  goto LAB_00844ebc;
code_r0x00844f78:
  *param_1 = *pfVar6;
  *pfVar6 = fVar13;
  iVar3 = iVar3 + 1;
LAB_00844f84:
  pfVar7 = (float *)(param_1 + 1);
  pfVar12 = (float *)(pfVar7);
  if (pfVar7 < pfVar6) {
    while( true ) {
      pfVar7 = (float *)(pfVar12 + -1);
      do {
        pfVar12 = (float *)(pfVar7);
        pfVar7 = (float *)(pfVar12 + 1);
        fVar13 = *pfVar7;
      } while (fVar13 < *pfVar8);
      pfVar12 = (float *)(pfVar12 + 2);
      do {
        pfVar6 = (float *)(pfVar6 + -1);
      } while (*pfVar8 <= *pfVar6);
      if (pfVar6 < pfVar7) break;
      *pfVar7 = *pfVar6;
      *pfVar6 = fVar13;
      iVar3 = iVar3 + 1;
      pfVar1 = (float *)(pfVar6);
      if (pfVar8 != pfVar7) {
        pfVar1 = (float *)(pfVar8);
      }
      pfVar8 = (float *)(pfVar1);
    }
  }
  if (pfVar7 != pfVar8) {
    fVar13 = *pfVar7;
    if (*pfVar8 < fVar13) {
      iVar3 = iVar3 + 1;
      *pfVar7 = *pfVar8;
      *pfVar8 = fVar13;
    }
  }
  if (iVar3 == 0) {
    uVar5 = (decltype(uVar5))FUN_00845510((float *)(param_1), (float *)(pfVar7));
    uVar4 = (decltype(uVar4))FUN_00845510((float *)(pfVar7 + 1), (float *)(param_2));
    if ((uVar4 & 1) != 0) goto LAB_00845140;
    pfVar8 = (float *)(pfVar7 + 1);
    if ((uVar5 & 1) != 0) goto LAB_00844ebc;
  }
  if ((long)param_2 - (long)pfVar7 <= (long)pfVar7 - (long)param_1) {
    FUN_00844e90(pfVar7 + 1,param_2);
    param_2 = pfVar7;
    goto LAB_00844eb0;
  }
  FUN_00844e90(param_1,pfVar7);
  pfVar8 = (float *)(pfVar7 + 1);
  goto LAB_00844ebc;
LAB_00845140:
  param_2 = pfVar7;
  if ((uVar5 & 1) != 0) {
    return;
  }
  goto LAB_00844eb0;
LAB_008451ec:
  fVar15 = *pfVar8;
  if (fVar15 < fVar13) {
    lVar2 = lVar9;
    do {
      lVar10 = lVar2;
      *(undefined4 *)((long)param_1 + lVar10 + 0xc) = *(undefined4 *)((long)param_1 + lVar10 + 8);
      if (lVar10 == -8) {
        pfVar11 = (float *)(param_1);
        goto LAB_00845230;
      }
      lVar2 = lVar10 + -4;
    } while (fVar15 < *(float *)((long)param_1 + lVar10 + 4));
    pfVar11 = (float *)((long)param_1 + lVar10 + 8);
LAB_00845230:
    *pfVar11 = fVar15;
  }
  if (pfVar8 + 1 == param_2) {
switchD_00845160_caseD_0:
    return;
  }
  fVar13 = *pfVar8;
  lVar9 = lVar9 + 4;
  pfVar8 = (float *)(pfVar8 + 1);
  goto LAB_008451ec;
}


static lift_fn_register lift_reg_FUN_00844e90(0x744e90UL, (void *)static_cast<void (*)(float *, float *)>(&FUN_00844e90));
