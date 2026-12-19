#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" int FUN_0084949c(long *param_1,long *param_2,long *param_3,long *param_4) LIFT_C_LABEL("FUN_0084949c");
// FUN_008495d8 @ 0x8495d8

bool FUN_008495d8(long *param_1,long *param_2) LIFT_C_LABEL("FUN_008495d8");
bool FUN_008495d8(long *param_1,long *param_2)

{
  long *plVar1;
  long lVar2;
  long *plVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  int iVar7;
  
  switch((long)param_2 - (long)param_1 >> 3) {
  case 0:
  case 1:
    break;
  case 2:
    lVar6 = *param_1;
    if (*(int *)(param_2[-1] + 100) < *(int *)(lVar6 + 100)) {
      *param_1 = param_2[-1];
      param_2[-1] = lVar6;
    }
    break;
  case 3:
    lVar6 = *param_1;
    lVar4 = param_1[1];
    lVar5 = param_2[-1];
    iVar7 = *(int *)(lVar4 + 100);
    if (iVar7 < *(int *)(lVar6 + 100)) {
      if (*(int *)(lVar5 + 100) < iVar7) {
        *param_1 = lVar5;
      }
      else {
        *param_1 = lVar4;
        param_1[1] = lVar6;
        if (*(int *)(lVar6 + 100) <= *(int *)(param_2[-1] + 100)) {
          return true;
        }
        param_1[1] = param_2[-1];
      }
      param_2[-1] = lVar6;
    }
    else if (*(int *)(lVar5 + 100) < iVar7) {
      param_1[1] = lVar5;
      param_2[-1] = lVar4;
      lVar6 = *param_1;
      if (*(int *)(param_1[1] + 100) < *(int *)(lVar6 + 100)) {
        *param_1 = param_1[1];
        param_1[1] = lVar6;
      }
    }
    break;
  case 4:
    FUN_0084949c((long *)(param_1), (long *)(param_1 + 1), (long *)(param_1 + 2), (long *)(param_2 + -1));
    break;
  case 5:
    plVar1 = (long *)(param_1 + 2);
    plVar3 = (long *)(param_1 + 3);
    FUN_0084949c((long *)(param_1), (long *)(param_1 + 1), (long *)(plVar1), (long *)(plVar3));
    lVar6 = param_1[3];
    if (*(int *)(param_2[-1] + 100) < *(int *)(lVar6 + 100)) {
      *plVar3 = param_2[-1];
      param_2[-1] = lVar6;
      lVar6 = *plVar3;
      lVar4 = *plVar1;
      if (*(int *)(lVar6 + 100) < *(int *)(lVar4 + 100)) {
        *plVar1 = lVar6;
        *plVar3 = lVar4;
        lVar4 = param_1[1];
        if (*(int *)(lVar6 + 100) < *(int *)(lVar4 + 100)) {
          lVar5 = *param_1;
          param_1[1] = lVar6;
          param_1[2] = lVar4;
          if (*(int *)(lVar6 + 100) < *(int *)(lVar5 + 100)) {
            *param_1 = lVar6;
            param_1[1] = lVar5;
          }
        }
      }
    }
    break;
  default:
    lVar6 = *param_1;
    lVar4 = param_1[1];
    lVar5 = param_1[2];
    iVar7 = *(int *)(lVar4 + 100);
    if (iVar7 < *(int *)(lVar6 + 100)) {
      if (*(int *)(lVar5 + 100) < iVar7) {
        *param_1 = lVar5;
      }
      else {
        *param_1 = lVar4;
        param_1[1] = lVar6;
        if (*(int *)(lVar6 + 100) <= *(int *)(lVar5 + 100)) goto LAB_008497e0;
        param_1[1] = lVar5;
      }
      param_1[2] = lVar6;
      lVar4 = lVar6;
    }
    else if (*(int *)(lVar5 + 100) < iVar7) {
      param_1[1] = lVar5;
      param_1[2] = lVar4;
      if (*(int *)(lVar5 + 100) < *(int *)(lVar6 + 100)) {
        *param_1 = lVar5;
        param_1[1] = lVar6;
      }
    }
    else {
LAB_008497e0:
      lVar4 = lVar5;
    }
    if (param_1 + 3 != param_2) {
      lVar6 = 0;
      iVar7 = 0;
      plVar1 = (long *)(param_1 + 3);
      do {
        lVar5 = *plVar1;
        if (*(int *)(lVar5 + 100) < *(int *)(lVar4 + 100)) {
          lVar4 = lVar6;
          do {
            lVar2 = lVar4;
            *(undefined8 *)((long)param_1 + lVar2 + 0x18) =
                 *(undefined8 *)((long)param_1 + lVar2 + 0x10);
            if (lVar2 == -0x10) {
              plVar3 = (long *)(param_1);
              goto LAB_0084984c;
            }
            lVar4 = lVar2 + -8;
          } while (*(int *)(lVar5 + 100) < *(int *)(*(long *)((long)param_1 + lVar2 + 8) + 100));
          plVar3 = (long *)((long)param_1 + lVar2 + 0x10);
LAB_0084984c:
          iVar7 = iVar7 + 1;
          *plVar3 = lVar5;
          if (iVar7 == 8) {
            return plVar1 + 1 == param_2;
          }
        }
        if (plVar1 + 1 == param_2) {
          return true;
        }
        lVar4 = *plVar1;
        lVar6 = lVar6 + 8;
        plVar1 = (long *)(plVar1 + 1);
      } while( true );
    }
  }
  return true;
}


static lift_fn_register lift_reg_FUN_008495d8(0x7495d8UL, (void *)static_cast<bool (*)(long *, long *)>(&FUN_008495d8));
