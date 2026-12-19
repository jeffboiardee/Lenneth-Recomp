#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" int FUN_00845388(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5) LIFT_C_LABEL("FUN_00845388");
// FUN_00845510 @ 0x845510

bool FUN_00845510(float *param_1,float *param_2) LIFT_C_LABEL("FUN_00845510");
bool FUN_00845510(float *param_1,float *param_2)

{
  long lVar1;
  float *pfVar2;
  long lVar3;
  int iVar4;
  long lVar5;
  float *pfVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  switch((long)param_2 - (long)param_1 >> 2) {
  case 0:
  case 1:
    break;
  case 2:
    fVar7 = *param_1;
    if (param_2[-1] < fVar7) {
      *param_1 = param_2[-1];
      param_2[-1] = fVar7;
    }
    break;
  case 3:
    fVar7 = *param_1;
    fVar8 = param_1[1];
    fVar9 = param_2[-1];
    if (fVar7 <= fVar8) {
      if (fVar9 < fVar8) {
        param_1[1] = fVar9;
        param_2[-1] = fVar8;
        fVar7 = *param_1;
        if (param_1[1] < fVar7) {
          *param_1 = param_1[1];
          param_1[1] = fVar7;
        }
      }
    }
    else {
      if (fVar8 <= fVar9) {
        *param_1 = fVar8;
        param_1[1] = fVar7;
        if (fVar7 <= param_2[-1]) {
          return true;
        }
        param_1[1] = param_2[-1];
      }
      else {
        *param_1 = fVar9;
      }
      param_2[-1] = fVar7;
    }
    break;
  case 4:
    fVar8 = *param_1;
    fVar7 = param_1[1];
    fVar9 = param_1[2];
    if (fVar8 <= fVar7) {
      if (fVar7 <= fVar9) {
LAB_00845714:
        fVar7 = fVar9;
      }
      else {
        param_1[1] = fVar9;
        param_1[2] = fVar7;
        if (fVar9 < fVar8) {
          *param_1 = fVar9;
          param_1[1] = fVar8;
        }
      }
    }
    else {
      if (fVar7 <= fVar9) {
        *param_1 = fVar7;
        param_1[1] = fVar8;
        if (fVar8 <= fVar9) goto LAB_00845714;
        param_1[1] = fVar9;
      }
      else {
        *param_1 = fVar9;
      }
      param_1[2] = fVar8;
      fVar7 = fVar8;
    }
    if (param_2[-1] < fVar7) {
      param_1[2] = param_2[-1];
      param_2[-1] = fVar7;
      fVar8 = param_1[1];
      fVar7 = param_1[2];
      if (fVar7 < fVar8) {
        fVar9 = *param_1;
        param_1[1] = fVar7;
        param_1[2] = fVar8;
        if (fVar7 < fVar9) {
          *param_1 = fVar7;
          param_1[1] = fVar9;
        }
      }
    }
    break;
  case 5:
    FUN_00845388((float *)(param_1), (float *)(param_1 + 1), (float *)(param_1 + 2), (float *)(param_1 + 3), (float *)(param_2 + -1));
    break;
  default:
    fVar8 = *param_1;
    fVar7 = param_1[1];
    fVar9 = param_1[2];
    if (fVar8 <= fVar7) {
      if (fVar7 <= fVar9) {
LAB_00845654:
        fVar7 = fVar9;
      }
      else {
        param_1[1] = fVar9;
        param_1[2] = fVar7;
        if (fVar9 < fVar8) {
          *param_1 = fVar9;
          param_1[1] = fVar8;
        }
      }
    }
    else {
      if (fVar7 <= fVar9) {
        *param_1 = fVar7;
        param_1[1] = fVar8;
        if (fVar8 <= fVar9) goto LAB_00845654;
        param_1[1] = fVar9;
      }
      else {
        *param_1 = fVar9;
      }
      param_1[2] = fVar8;
      fVar7 = fVar8;
    }
    if (param_1 + 3 != param_2) {
      lVar3 = 0;
      iVar4 = 0;
      pfVar2 = (float *)(param_1 + 3);
      do {
        fVar8 = *pfVar2;
        if (fVar8 < fVar7) {
          lVar1 = lVar3;
          do {
            lVar5 = lVar1;
            *(undefined4 *)((long)param_1 + lVar5 + 0xc) =
                 *(undefined4 *)((long)param_1 + lVar5 + 8);
            if (lVar5 == -8) {
              pfVar6 = (float *)(param_1);
              goto LAB_008456b0;
            }
            lVar1 = lVar5 + -4;
          } while (fVar8 < *(float *)((long)param_1 + lVar5 + 4));
          pfVar6 = (float *)((long)param_1 + lVar5 + 8);
LAB_008456b0:
          iVar4 = iVar4 + 1;
          *pfVar6 = fVar8;
          if (iVar4 == 8) {
            return pfVar2 + 1 == param_2;
          }
        }
        if (pfVar2 + 1 == param_2) {
          return true;
        }
        fVar7 = *pfVar2;
        lVar3 = lVar3 + 4;
        pfVar2 = (float *)(pfVar2 + 1);
      } while( true );
    }
  }
  return true;
}


static lift_fn_register lift_reg_FUN_00845510(0x745510UL, (void *)static_cast<bool (*)(float *, float *)>(&FUN_00845510));
