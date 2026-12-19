#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_008697fc(long *param_1,int *param_2,ulong param_3,ulong param_4,ulong param_5,int param_6) LIFT_C_LABEL("FUN_008697fc");
extern "C" long s3tc_decode(...);
// s3tc_decode @ 0x8696e4

/* s3tc_decode(unsigned char*, unsigned char*, int, int, S3TCDecodeFlag) */

void s3tc_decode(undefined8 *param_1,long param_2,int param_3,int param_4,int param_5)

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
LAB_00869778:
            uVar3 = 1;
            uVar4 = *local_58;
            local_58 = (undefined8 *)(local_58 + 1);
LAB_00869788:
            FUN_008697fc((long *)(&local_58), (int *)(param_2), (ulong)(param_3), (ulong)(uVar3), (ulong)(uVar4), (int)(uVar5));
          }
          else {
            if (param_5 == 3) {
              uVar5 = 3;
              goto LAB_00869778;
            }
            if (param_5 == 1) {
              uVar5 = 1;
              uVar3 = 0;
              uVar4 = 0;
              goto LAB_00869788;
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


static lift_fn_register lift_reg_s3tc_decode(0x7696e4UL, (void *)static_cast<void (*)(undefined8 *, long, int, int, int)>(&s3tc_decode));
