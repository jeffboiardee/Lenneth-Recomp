#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00990f40 @ 0x990f40

long FUN_00990f40(long *param_1,ulong param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6) LIFT_C_LABEL("FUN_00990f40");
long FUN_00990f40(long *param_1,ulong param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  long lVar1;
  ulong uVar2;
  uint uVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  
  uVar3 = (uint)param_2;
  lVar7 = param_1[1];
  lVar5 = lVar7;
  if (uVar3 != 1) {
    lVar5 = *param_1;
    *(uint *)(lVar5 + 0x2c) = uVar3;
    *(undefined4 *)(lVar5 + 0x28) = 0xf;
    lift_icall((void *)(*param_1), (void *)param_1);
    lVar5 = param_1[1];
    if (1 < uVar3) {
      lVar6 = *param_1;
      *(uint *)(lVar6 + 0x2c) = uVar3;
      *(undefined4 *)(lVar6 + 0x28) = 0xf;
      lift_icall((void *)(*param_1), param_1);
    }
  }
  uVar2 = -(param_2 >> 0x1f & 1) & 0xfffffff800000000 | (param_2 & 0xffffffff) << 3;
  lVar6 = lVar5 + uVar2;
  puVar8 = (undefined8 *)(*(undefined8 **)(lVar6 + 0x68));
  puVar9 = (undefined8 *)(puVar8);
  if (puVar8 != (undefined8 *)0x0) {
    uVar2 = puVar8[2];
    if (uVar2 < 0x98) {
      do {
        puVar8 = (undefined8 *)*puVar9;
        if (puVar8 == (undefined8 *)0x0) {
          uVar2 = *(ulong *)(&DAT_00a6ad00 + (long)(int)uVar3 * 8);
          goto LAB_00991014;
        }
        uVar2 = puVar8[2];
        puVar9 = (undefined8 *)(puVar8);
      } while (uVar2 < 0x98);
    }
    lVar5 = puVar8[1] + 0x18;
    lVar6 = puVar8[1] + 0x98;
LAB_009910c4:
    puVar8[1] = (undefined8)(lVar6);
    lVar6 = (long)puVar8 + lVar5;
    puVar8[2] = (undefined8)(uVar2 - 0x98);
    *(undefined8 *)((long)puVar8 + lVar5) = 0;
    *(undefined8 *)(lVar6 + 0x30) = *(undefined8 *)(lVar7 + 0x88);
    *(undefined4 *)(lVar6 + 8) = param_5;
    *(undefined4 *)(lVar6 + 0xc) = param_4;
    *(undefined4 *)(lVar6 + 0x10) = param_6;
    *(undefined4 *)(lVar6 + 0x24) = param_3;
    *(undefined4 *)(lVar6 + 0x2c) = 0;
    *(long *)(lVar7 + 0x88) = lVar6;
    return lVar6;
  }
  uVar2 = *(ulong *)(&DAT_00a6ad10 + uVar2);
LAB_00991014:
  if (0x3b9ac950 < uVar2) {
    uVar2 = 0x3b9ac950;
  }
  do {
    lVar1 = uVar2 + 0xb0;
    puVar8 = (undefined8 *)jpeg_get_small(param_1,lVar1);
    while( true ) {
      if (puVar8 != (undefined8 *)0x0) {
        uVar2 = uVar2 + 0x98;
        *(long *)(lVar5 + 0x98) = *(long *)(lVar5 + 0x98) + lVar1;
        *puVar8 = (undefined8)(0);
        puVar8[1] = (undefined8)(0);
        puVar8[2] = (undefined8)(uVar2);
        if (puVar9 == (undefined8 *)0x0) {
          *(undefined8 **)(lVar6 + 0x68) = puVar8;
          lVar6 = 0x98;
          lVar5 = 0x18;
        }
        else {
          *puVar9 = (undefined8)(puVar8);
          lVar6 = 0x98;
          lVar5 = 0x18;
        }
        goto LAB_009910c4;
      }
      uVar2 = uVar2 >> 1;
      if (0x31 < uVar2) break;
      lVar4 = *param_1;
      lVar1 = uVar2 + 0xb0;
      *(undefined4 *)(lVar4 + 0x2c) = 2;
      *(undefined4 *)(lVar4 + 0x28) = 0x38;
      lift_icall((void *)(*param_1), param_1);
      puVar8 = (undefined8 *)jpeg_get_small(param_1,lVar1);
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_00990f40(0x890f40UL, (void *)static_cast<long (*)(long *, ulong, undefined4, undefined4, undefined4, undefined4)>(&FUN_00990f40));
