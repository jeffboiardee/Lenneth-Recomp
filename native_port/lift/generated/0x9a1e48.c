#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
// FUN_009a1e48 @ 0x9a1e48

undefined8 FUN_009a1e48(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_009a1e48");
undefined8 FUN_009a1e48(long param_1,undefined8 *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  long lVar4;
  int iVar5;
  uint uVar6;
  ulong uVar7;
  undefined8 *puVar8;
  code *pcVar9;
  int iVar10;
  long lVar11;
  undefined8 local_28;
  undefined8 local_20;
  long local_18;
  int local_10;
  long local_8;
  
  lVar11 = *(long *)(param_1 + 0x270);
  if ((*(int *)(param_1 + 0x174) != 0) && (*(int *)(lVar11 + 0x40) == 0)) {
    iVar10 = *(int *)(lVar11 + 0x20);
    lVar4 = *(long *)(param_1 + 0x268);
    iVar3 = iVar10 + 7;
    if (-1 < iVar10) {
      iVar3 = iVar10;
    }
    pcVar9 = (code *)(*(void **)(lVar4 + 0x10));
    *(int *)(lVar4 + 0x24) = *(int *)(lVar4 + 0x24) + (iVar3 >> 3);
    *(undefined4 *)(lVar11 + 0x20) = 0;
    iVar3 = lift_fcall((unsigned long)((unsigned long)pcVar9));
    if (iVar3 == 0) {
      return 0;
    }
    if (0 < *(int *)(param_1 + 0x1c0)) {
      memset((void *)(lVar11 + 0x2c),0,((ulong)(*(int *)(param_1 + 0x1c0) - 1) + 1) * 4);
    }
    uVar2 = *(undefined4 *)(param_1 + 0x174);
    iVar3 = *(int *)(param_1 + 0x23c);
    *(undefined4 *)(lVar11 + 0x28) = 0;
    *(undefined4 *)(lVar11 + 0x40) = uVar2;
    if (iVar3 == 0) {
      *(undefined4 *)(lVar11 + 0x3c) = 0;
    }
  }
  puVar8 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  iVar3 = *(int *)(param_1 + 0x1f0);
  uVar1 = *(uint *)(param_1 + 0x228);
  local_28 = *puVar8;
  local_20 = puVar8[1];
  lVar4 = *(long *)(lVar11 + 0x18);
  uVar6 = *(uint *)(lVar11 + 0x20);
  uVar7 = (ulong)uVar6;
  if (0 < iVar3) {
    iVar10 = 0;
    local_8 = param_1;
    do {
      iVar10 = iVar10 + 1;
      iVar5 = (int)uVar7;
      if ((int)uVar7 < 1) {
        iVar3 = FUN_0099f3fc(&local_28,lVar4,uVar7,1);
        if (iVar3 == 0) {
          return 0;
        }
        iVar3 = *(int *)(param_1 + 0x1f0);
        lVar4 = local_18;
        iVar5 = local_10;
      }
      uVar6 = iVar5 - 1;
      uVar7 = (ulong)uVar6;
      if ((lVar4 >> (uVar7 & 0x3f) & 1U) != 0) {
        *(ushort *)*param_2 = (ushort)(1 << (ulong)(uVar1 & 0x1f)) | *(ushort *)*param_2;
      }
      param_2 = param_2 + 1;
    } while (iVar10 < iVar3);
    puVar8 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  }
  iVar3 = *(int *)(lVar11 + 0x40);
  puVar8[1] = (undefined8)(local_20);
  *puVar8 = (undefined8)(local_28);
  *(long *)(lVar11 + 0x18) = lVar4;
  *(uint *)(lVar11 + 0x20) = uVar6;
  *(int *)(lVar11 + 0x40) = iVar3 + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_009a1e48(0x8a1e48UL, (void *)static_cast<undefined8 (*)(long, undefined8 *)>(&FUN_009a1e48));
