#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long FUN_0099097c(long *param_1,uint param_2,ulong param_3,uint param_4) LIFT_C_LABEL("FUN_0099097c");
extern "C" long FUN_00990b4c(long *param_1,uint param_2,ulong param_3,uint param_4) LIFT_C_LABEL("FUN_00990b4c");
// FUN_00990d04 @ 0x990d04

void FUN_00990d04(long param_1) LIFT_C_LABEL("FUN_00990d04");
void FUN_00990d04(long param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  long lVar5;
  long *plVar6;
  ulong uVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  
  lVar10 = *(long *)(param_1 + 8);
  plVar6 = (long *)(*(long **)(lVar10 + 0x88));
  if (plVar6 == (long *)0x0) {
    plVar6 = (long *)(*(long **)(lVar10 + 0x90));
    lVar9 = 0;
    lVar8 = 0;
    if (plVar6 != (long *)0x0) goto LAB_00990d74;
  }
  else {
    lVar9 = 0;
    lVar8 = 0;
    do {
      while (*plVar6 == 0) {
        puVar1 = (uint *)((long)plVar6 + 0xc);
        puVar2 = (uint *)(plVar6 + 2);
        puVar3 = (uint *)(plVar6 + 1);
        plVar6 = (long *)plVar6[6];
        lVar8 = lVar8 + (ulong)*puVar2 * (ulong)*puVar1;
        lVar9 = lVar9 + (ulong)*puVar1 * (ulong)*puVar3;
        if (plVar6 == (long *)0x0) goto LAB_00990d60;
      }
      plVar6 = (long *)plVar6[6];
    } while (plVar6 != (long *)0x0);
LAB_00990d60:
    for (plVar6 = (long *)(*(long **)(lVar10 + 0x90)); plVar6 != (long *)0x0; plVar6 = (long *)plVar6[6]) {
LAB_00990d74:
      while (*plVar6 != 0) {
        plVar6 = (long *)plVar6[6];
        if (plVar6 == (long *)0x0) goto LAB_00990da0;
      }
      lVar8 = lVar8 + (ulong)*(uint *)(plVar6 + 2) * (ulong)*(uint *)((long)plVar6 + 0xc) * 0x80;
      lVar9 = lVar9 + (ulong)*(uint *)((long)plVar6 + 0xc) * (ulong)*(uint *)(plVar6 + 1) * 0x80;
    }
LAB_00990da0:
    if (0 < lVar8) {
      lVar5 = (decltype(lVar5))jpeg_mem_available(param_1,lVar8,lVar9,*(undefined8 *)(lVar10 + 0x98));
      if (lVar5 < lVar9) {
        lVar9 = 0;
        if (lVar8 != 0) {
          lVar9 = lVar5 / lVar8;
        }
        if (lVar9 < 1) {
          lVar9 = 1;
        }
      }
      else {
        lVar9 = 1000000000;
      }
      for (plVar6 = (long *)(*(long **)(lVar10 + 0x88)); plVar6 != (long *)0x0; plVar6 = (long *)plVar6[6]) {
        while (*plVar6 != 0) {
          plVar6 = (long *)plVar6[6];
          if (plVar6 == (long *)0x0) goto LAB_00990e44;
        }
        uVar7 = (ulong)*(uint *)(plVar6 + 1);
        uVar4 = *(uint *)(plVar6 + 2);
        lVar8 = 0;
        if ((ulong)uVar4 != 0) {
          lVar8 = (long)(uVar7 - 1) / (long)(ulong)uVar4;
        }
        if (lVar8 < lVar9) {
          *(uint *)((long)plVar6 + 0x14) = *(uint *)(plVar6 + 1);
        }
        else {
          *(uint *)((long)plVar6 + 0x14) = uVar4 * (int)lVar9;
          jpeg_open_backing_store(param_1,plVar6 + 7,uVar7 * *(uint *)((long)plVar6 + 0xc));
          *(undefined4 *)((long)plVar6 + 0x2c) = 1;
          uVar7 = (ulong)*(uint *)((long)plVar6 + 0x14);
        }
        lVar8 = (decltype(lVar8))FUN_0099097c((long *)(param_1), (uint)(1), (ulong)(*(undefined4 *)((long)plVar6 + 0xc)), (uint)(uVar7));
        *(undefined4 *)(plVar6 + 3) = *(undefined4 *)(lVar10 + 0xa0);
        *plVar6 = lVar8;
        *(undefined4 *)((long)plVar6 + 0x1c) = 0;
        *(undefined4 *)(plVar6 + 4) = 0;
        *(undefined4 *)(plVar6 + 5) = 0;
      }
LAB_00990e44:
      for (plVar6 = (long *)(*(long **)(lVar10 + 0x90)); plVar6 != (long *)0x0; plVar6 = (long *)plVar6[6]) {
        while (*plVar6 != 0) {
          plVar6 = (long *)plVar6[6];
          if (plVar6 == (long *)0x0) {
            return;
          }
        }
        uVar7 = (ulong)*(uint *)(plVar6 + 1);
        uVar4 = *(uint *)(plVar6 + 2);
        lVar8 = 0;
        if ((ulong)uVar4 != 0) {
          lVar8 = (long)(uVar7 - 1) / (long)(ulong)uVar4;
        }
        if (lVar8 < lVar9) {
          *(uint *)((long)plVar6 + 0x14) = *(uint *)(plVar6 + 1);
        }
        else {
          *(uint *)((long)plVar6 + 0x14) = uVar4 * (int)lVar9;
          jpeg_open_backing_store(param_1,plVar6 + 7,uVar7 * *(uint *)((long)plVar6 + 0xc) * 0x80);
          *(undefined4 *)((long)plVar6 + 0x2c) = 1;
          uVar7 = (ulong)*(uint *)((long)plVar6 + 0x14);
        }
        lVar8 = (decltype(lVar8))FUN_00990b4c((long *)(param_1), (uint)(1), (ulong)(*(undefined4 *)((long)plVar6 + 0xc)), (uint)(uVar7));
        *(undefined4 *)(plVar6 + 3) = *(undefined4 *)(lVar10 + 0xa0);
        *plVar6 = lVar8;
        *(undefined4 *)((long)plVar6 + 0x1c) = 0;
        *(undefined4 *)(plVar6 + 4) = 0;
        *(undefined4 *)(plVar6 + 5) = 0;
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_00990d04(0x890d04UL, (void *)static_cast<void (*)(long)>(&FUN_00990d04));
