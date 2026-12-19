#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0085e3d0(long *param_1,int *param_2,ulong param_3,ulong param_4,ulong param_5,int param_6) LIFT_C_LABEL("FUN_0085e3d0");
extern "C" long atitc_decode(...);
// atitc_decode @ 0x85e2b8

/* atitc_decode(unsigned char*, unsigned char*, int, int, ATITCDecodeFlag) */

void atitc_decode(undefined8 *param_1,long param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  int iVar6;
  int iVar7;
  undefined8 *local_58;
  
  iVar1 = param_4 + 3;
  if (-1 < param_4) {
    iVar1 = param_4;
  }
  if (3 < param_4) {
    iVar2 = param_3 + 3;
    if (-1 < param_3) {
      iVar2 = param_3;
    }
    iVar6 = 0;
    local_58 = (undefined8 *)(param_1);
    do {
      iVar7 = iVar2 >> 2;
      if (3 < param_3) {
        do {
          if (param_5 == 5) {
            uVar5 = 5;
LAB_0085e34c:
            uVar3 = 1;
            uVar4 = *local_58;
            local_58 = (undefined8 *)(local_58 + 1);
LAB_0085e35c:
            FUN_0085e3d0((long *)(&local_58), (int *)(param_2), (ulong)(param_3), (ulong)(uVar3), (ulong)(uVar4), (int)(uVar5));
          }
          else {
            if (param_5 == 3) {
              uVar5 = 3;
              goto LAB_0085e34c;
            }
            if (param_5 == 1) {
              uVar5 = 1;
              uVar3 = 0;
              uVar4 = 0;
              goto LAB_0085e35c;
            }
          }
          iVar7 = iVar7 + -1;
          param_2 = param_2 + 0x10;
        } while (iVar7 != 0);
      }
      iVar6 = iVar6 + 1;
      param_2 = param_2 + (long)(param_3 * 3) * 4;
    } while (iVar6 != iVar1 >> 2);
  }
  return;
}


static lift_fn_register lift_reg_atitc_decode(0x75e2b8UL, (void *)static_cast<void (*)(undefined8 *, long, int, int, int)>(&atitc_decode));
