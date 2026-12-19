#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099f3fc @ 0x99f3fc

undefined8 FUN_0099f3fc(long *param_1,ulong param_2,int param_3,int param_4) LIFT_C_LABEL("FUN_0099f3fc");
undefined8 FUN_0099f3fc(long *param_1,ulong param_2,int param_3,int param_4)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  ulong uVar4;
  byte *pbVar5;
  long lVar6;
  long lVar7;
  byte *pbVar8;
  long *plVar9;
  
  plVar9 = (long *)param_1[4];
  pbVar8 = (byte *)*param_1;
  lVar7 = param_1[1];
  if (*(int *)((long)plVar9 + 0x23c) == 0) {
    for (; param_3 < 0x19; param_3 = param_3 + 8) {
      if (lVar7 == 0) {
        iVar3 = lift_icall((void *)(plVar9[5] + 0x18), plVar9);
        if (iVar3 == 0) {
          return 0;
        }
        pbVar8 = (byte *)(*(byte **)plVar9[5]);
        lVar7 = ((undefined8 *)plVar9[5])[1];
      }
      bVar1 = *pbVar8;
      lVar7 = lVar7 + -1;
      pbVar8 = (byte *)(pbVar8 + 1);
      if (bVar1 == 0xff) {
        do {
          while (lVar7 == 0) {
            iVar3 = lift_icall((void *)(plVar9[5] + 0x18), plVar9);
            if (iVar3 == 0) {
              return 0;
            }
            pbVar5 = (byte *)(*(byte **)plVar9[5]);
            pbVar8 = (byte *)(pbVar5 + 1);
            bVar1 = *pbVar5;
            lVar7 = ((undefined8 *)plVar9[5])[1] + -1;
            if (bVar1 != 0xff) goto LAB_0099f4ec;
          }
          pbVar5 = (byte *)(pbVar8 + 1);
          bVar1 = *pbVar8;
          lVar7 = lVar7 + -1;
          pbVar8 = (byte *)(pbVar5);
        } while (bVar1 == 0xff);
LAB_0099f4ec:
        if (bVar1 != 0) {
          *(uint *)((long)plVar9 + 0x23c) = (uint)(ulong)bVar1;
          goto LAB_0099f524;
        }
        uVar4 = 0xff;
      }
      else {
        uVar4 = (ulong)bVar1;
      }
      param_2 = uVar4 | param_2 << 8;
    }
  }
  else {
LAB_0099f524:
    if (param_3 < param_4) {
      if (*(int *)(plVar9[0x4e] + 0x3c) == 0) {
        lVar6 = *plVar9;
        *(undefined4 *)(lVar6 + 0x28) = 0x78;
        lift_icall((void *)(lVar6 + 8), plVar9,0xffffffff);
        *(undefined4 *)(plVar9[0x4e] + 0x3c) = 1;
      }
      uVar2 = 0x19 - param_3;
      param_3 = 0x19;
      param_2 = param_2 << ((ulong)uVar2 & 0x3f);
    }
  }
  *param_1 = (long)pbVar8;
  param_1[1] = lVar7;
  param_1[2] = param_2;
  *(int *)(param_1 + 3) = param_3;
  return 1;
}


static lift_fn_register lift_reg_FUN_0099f3fc(0x89f3fcUL, (void *)static_cast<undefined8 (*)(long *, ulong, int, int)>(&FUN_0099f3fc));
