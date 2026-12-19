#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098fd70 @ 0x98fd70

long FUN_0098fd70(long *param_1,ulong param_2,ulong param_3) LIFT_C_LABEL("FUN_0098fd70");
long FUN_0098fd70(long *param_1,ulong param_2,ulong param_3)

{
  long lVar1;
  ulong uVar2;
  uint uVar3;
  long lVar4;
  long lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  long lVar8;
  
  lVar8 = param_1[1];
  if (0x3b9ac9e8 < param_3) {
    lVar5 = *param_1;
    *(undefined4 *)(lVar5 + 0x2c) = 1;
    *(undefined4 *)(lVar5 + 0x28) = 0x38;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  if ((param_3 & 7) != 0) {
    param_3 = (param_3 + 8) - (param_3 & 7);
  }
  uVar3 = (uint)param_2;
  if (1 < uVar3) {
    lVar5 = *param_1;
    *(uint *)(lVar5 + 0x2c) = uVar3;
    *(undefined4 *)(lVar5 + 0x28) = 0xf;
    lift_icall((void *)(*param_1), param_1);
  }
  uVar2 = -(param_2 >> 0x1f & 1) & 0xfffffff800000000 | (param_2 & 0xffffffff) << 3;
  lVar5 = lVar8 + uVar2;
  puVar6 = (undefined8 *)(*(undefined8 **)(lVar5 + 0x68));
  puVar7 = (undefined8 *)(puVar6);
  if (puVar6 != (undefined8 *)0x0) {
    uVar2 = puVar6[2];
    if (uVar2 < param_3) {
      do {
        puVar6 = (undefined8 *)*puVar7;
        if (puVar6 == (undefined8 *)0x0) {
          uVar2 = *(ulong *)(&DAT_00a6ad00 + (long)(int)uVar3 * 8);
          goto LAB_0098fe30;
        }
        uVar2 = puVar6[2];
        puVar7 = (undefined8 *)(puVar6);
      } while (uVar2 < param_3);
    }
    lVar5 = puVar6[1];
    lVar8 = lVar5 + 0x18;
LAB_0098fedc:
    puVar6[1] = (undefined8)(lVar5 + param_3);
    puVar6[2] = (undefined8)(uVar2 - param_3);
    return (long)puVar6 + lVar8;
  }
  uVar2 = *(ulong *)(&DAT_00a6ad10 + uVar2);
LAB_0098fe30:
  if (0x3b9ac9e8 - param_3 < uVar2) {
    uVar2 = 0x3b9ac9e8 - param_3;
  }
  do {
    lVar1 = uVar2 + param_3 + 0x18;
    puVar6 = (undefined8 *)jpeg_get_small(param_1,lVar1);
    while( true ) {
      if (puVar6 != (undefined8 *)0x0) {
        uVar2 = uVar2 + param_3;
        *(long *)(lVar8 + 0x98) = *(long *)(lVar8 + 0x98) + lVar1;
        *puVar6 = (undefined8)(0);
        puVar6[1] = (undefined8)(0);
        puVar6[2] = (undefined8)(uVar2);
        if (puVar7 == (undefined8 *)0x0) {
          *(undefined8 **)(lVar5 + 0x68) = puVar6;
          lVar5 = 0;
          lVar8 = 0x18;
        }
        else {
          *puVar7 = (undefined8)(puVar6);
          lVar5 = 0;
          lVar8 = 0x18;
        }
        goto LAB_0098fedc;
      }
      uVar2 = uVar2 >> 1;
      if (0x31 < uVar2) break;
      lVar4 = *param_1;
      lVar1 = uVar2 + param_3 + 0x18;
      *(undefined4 *)(lVar4 + 0x2c) = 2;
      *(undefined4 *)(lVar4 + 0x28) = 0x38;
      lift_icall((void *)(*param_1), param_1);
      puVar6 = (undefined8 *)jpeg_get_small(param_1,lVar1);
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_0098fd70(0x88fd70UL, (void *)static_cast<long (*)(long *, ulong, ulong)>(&FUN_0098fd70));
