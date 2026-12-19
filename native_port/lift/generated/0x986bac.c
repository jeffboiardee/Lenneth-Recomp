#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00986bac @ 0x986bac

undefined8 FUN_00986bac(long *param_1) LIFT_C_LABEL("FUN_00986bac");
undefined8 FUN_00986bac(long *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  long lVar4;
  long lVar5;
  long *plVar6;
  uint uVar7;
  
  plVar6 = (long *)param_1[5];
  lVar5 = plVar6[1];
  pbVar3 = (byte *)*plVar6;
  do {
    if (lVar5 == 0) {
      iVar2 = lift_fcall((unsigned long)(plVar6[3]), param_1);
      if (iVar2 == 0) {
        return 0;
      }
      pbVar3 = (byte *)*plVar6;
      lVar5 = plVar6[1];
    }
    bVar1 = *pbVar3;
    while( true ) {
      pbVar3 = (byte *)(pbVar3 + 1);
      lVar5 = lVar5 + -1;
      if (bVar1 == 0xff) break;
      *(int *)(param_1[0x4d] + 0x24) = *(int *)(param_1[0x4d] + 0x24) + 1;
      plVar6[1] = lVar5;
      *plVar6 = (long)pbVar3;
      if (lVar5 == 0) {
        iVar2 = lift_fcall((unsigned long)(plVar6[3]), param_1);
        if (iVar2 == 0) {
          return 0;
        }
        pbVar3 = (byte *)*plVar6;
        lVar5 = plVar6[1];
      }
      bVar1 = *pbVar3;
    }
    do {
      while (lVar5 == 0) {
        iVar2 = lift_fcall((unsigned long)(plVar6[3]), param_1);
        if (iVar2 == 0) {
          return 0;
        }
        pbVar3 = (byte *)*plVar6 + 1;
        bVar1 = *(byte *)*plVar6;
        lVar5 = plVar6[1] + -1;
        if (bVar1 != 0xff) goto LAB_00986c84;
      }
      bVar1 = *pbVar3;
      pbVar3 = (byte *)(pbVar3 + 1);
      lVar5 = lVar5 + -1;
    } while (bVar1 == 0xff);
LAB_00986c84:
    uVar7 = (uint)bVar1;
    if (uVar7 != 0) {
      if (*(int *)(param_1[0x4d] + 0x24) != 0) {
        lVar4 = *param_1;
        *(int *)(lVar4 + 0x2c) = *(int *)(param_1[0x4d] + 0x24);
        *(undefined4 *)(lVar4 + 0x28) = 0x77;
        *(uint *)(*param_1 + 0x30) = uVar7;
        lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
        *(undefined4 *)(param_1[0x4d] + 0x24) = 0;
      }
      *(uint *)((long)param_1 + 0x23c) = uVar7;
      *plVar6 = (long)pbVar3;
      plVar6[1] = lVar5;
      return 1;
    }
    *(int *)(param_1[0x4d] + 0x24) = *(int *)(param_1[0x4d] + 0x24) + 2;
    *plVar6 = (long)pbVar3;
    plVar6[1] = lVar5;
  } while( true );
}

static lift_fn_register lift_reg_FUN_00986bac_886bac(0x886bacUL, (void *)static_cast<undefined8 (*)(long *)>(&FUN_00986bac));
