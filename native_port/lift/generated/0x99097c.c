#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long FUN_0098fd70(long *param_1,ulong param_2,ulong param_3) LIFT_C_LABEL("FUN_0098fd70");
// FUN_0099097c @ 0x99097c

long FUN_0099097c(long *param_1,uint param_2,ulong param_3,uint param_4) LIFT_C_LABEL("FUN_0099097c");
long FUN_0099097c(long *param_1,uint param_2,ulong param_3,uint param_4)

{
  uint uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  long lVar4;
  uint uVar5;
  long lVar6;
  uint uVar7;
  long lVar8;
  ulong uVar9;
  
  param_3 = param_3 & 0xffffffff;
  uVar9 = 0;
  if (param_3 != 0) {
    uVar9 = 0x3b9ac9e8 / param_3;
  }
  lVar6 = param_1[1];
  if (uVar9 == 0) {
    puVar2 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar2 + 5) = 0x48;
    lift_fcall((unsigned long)(*puVar2));
  }
  uVar7 = param_4;
  if (uVar9 < param_4) {
    uVar7 = (uint)uVar9;
  }
  *(uint *)(lVar6 + 0xa0) = uVar7;
  uVar5 = 0;
  lVar6 = (decltype(lVar6))FUN_0098fd70((long *)(param_1), (ulong)(param_2), (ulong)((ulong)param_4 << 3));
  if (param_4 != 0) {
    do {
      if (param_4 - uVar5 < uVar7) {
        uVar7 = param_4 - uVar5;
      }
      lVar8 = param_1[1];
      uVar9 = uVar7 * param_3;
      if (0x3b9ac9e8 < uVar9) {
        lVar4 = *param_1;
        *(undefined4 *)(lVar4 + 0x2c) = 3;
        *(undefined4 *)(lVar4 + 0x28) = 0x38;
        lift_icall((void *)(*param_1), param_1);
      }
      if ((uVar9 & 7) != 0) {
        uVar9 = (uVar9 + 8) - (uVar9 & 7);
      }
      if (1 < param_2) {
        lVar4 = *param_1;
        *(uint *)(lVar4 + 0x2c) = param_2;
        *(undefined4 *)(lVar4 + 0x28) = 0xf;
        lift_icall((void *)(*param_1), param_1);
      }
      puVar2 = (undefined8 *)jpeg_get_large(param_1,uVar9 + 0x18);
      if (puVar2 == (undefined8 *)0x0) {
        lVar4 = *param_1;
        *(undefined4 *)(lVar4 + 0x2c) = 4;
        *(undefined4 *)(lVar4 + 0x28) = 0x38;
        lift_icall((void *)(*param_1), param_1);
      }
      lVar4 = lVar8 + (long)(int)param_2 * 8;
      *(ulong *)(lVar8 + 0x98) = *(long *)(lVar8 + 0x98) + 0x18 + uVar9;
      puVar3 = (undefined8 *)(puVar2 + 3);
      *puVar2 = (undefined8)(*(undefined8 *)(lVar4 + 0x78));
      puVar2[1] = (undefined8)(uVar9);
      puVar2[2] = (undefined8)(0);
      *(undefined8 **)(lVar4 + 0x78) = puVar2;
      if (uVar7 != 0) {
        uVar1 = uVar7 + uVar5;
        do {
          *(undefined8 **)(lVar6 + (ulong)uVar5 * 8) = puVar3;
          uVar5 = uVar5 + 1;
          puVar3 = (undefined8 *)((long)puVar3 + param_3);
        } while (uVar5 != uVar1);
      }
    } while (uVar5 < param_4);
  }
  return lVar6;
}


static lift_fn_register lift_reg_FUN_0099097c(0x89097cUL, (void *)static_cast<long (*)(long *, uint, ulong, uint)>(&FUN_0099097c));
