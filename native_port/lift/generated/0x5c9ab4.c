#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspSasPlay @ 0x5c9ab4

uint pspSasPlay(undefined8 param_1)

{
  uint uVar1;
  byte *pbVar2;
  long lVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  uint *puVar7;
  
  pbVar4 = (decltype(pbVar4))lift_load(&DAT_00d50d10, 0, 8);
  pbVar6 = (decltype(pbVar6))lift_load(&DAT_00d50d00, 0, 8);
  if ((byte *)lift_load(&DAT_00d50d10, 0, 8) == (byte *)0x0) {
    if ((byte *)lift_load(&DAT_00d50d00, 0, 8) == (byte *)0x0) {
      pbVar4 = (byte *)0x0;
      lVar3 = lRam0000000000000010;
    }
    else {
      pbVar2 = (decltype(pbVar2))lift_load(&DAT_00d50d00, 0, 8);
      pbVar5 = (decltype(pbVar5))lift_load(&DAT_00d50d00, 0, 8);
      do {
        pbVar4 = (byte *)(pbVar5);
        if (*(int *)(pbVar5 + 4) <= *(int *)(pbVar2 + 4)) {
          pbVar4 = (byte *)(pbVar2);
        }
        pbVar5 = (byte *)(*(byte **)(pbVar5 + 8));
        pbVar2 = (byte *)(pbVar4);
      } while (pbVar5 != (byte *)0x0);
      lVar3 = *(long *)(pbVar4 + 0x10);
    }
    if (lVar3 != 0) {
      *(undefined8 *)(lVar3 + 8) = *(undefined8 *)(pbVar4 + 8);
    }
    if (*(long *)(pbVar4 + 8) != 0) {
      *(undefined8 *)(*(long *)(pbVar4 + 8) + 0x10) = *(undefined8 *)(pbVar4 + 0x10);
    }
    if (pbVar6 == pbVar4) {
      *(uint64_t *)&DAT_00d50d00 = (uint64_t)(*(byte **)(pbVar4 + 8));
    }
    if ((*(int64_t *)&DAT_00d50d08) == pbVar4) {
      *(uint64_t *)&DAT_00d50d08 = (uint64_t)(*(byte **)(pbVar4 + 0x10));
    }
  }
  else {
    if (*(long *)(lift_load(&DAT_00d50d10, 0, 8) + 0x10) != 0) {
      *(undefined8 *)(*(long *)(lift_load(&DAT_00d50d10, 0, 8) + 0x10) + 8) = *(undefined8 *)(lift_load(&DAT_00d50d10, 0, 8) + 8);
    }
    if (*(long *)(pbVar4 + 8) != 0) {
      *(undefined8 *)(*(long *)(pbVar4 + 8) + 0x10) = *(undefined8 *)(pbVar4 + 0x10);
    }
    if ((*(int64_t *)&DAT_00d50d10) == pbVar4) {
      *(uint64_t *)&DAT_00d50d10 = (uint64_t)(*(byte **)(pbVar4 + 8));
    }
    if ((*(int64_t *)&DAT_00d50d18) == pbVar4) {
      *(uint64_t *)&DAT_00d50d18 = (uint64_t)(*(byte **)(pbVar4 + 0x10));
    }
  }
  lVar3 = (long)*(int *)pbVar4;
  pbVar6 = (byte *)(&DAT_00d50b80 + lVar3 * 0xc);
  (&DAT_00d50ba0)[lVar3 * 6] = param_1;
  (&DAT_00d50b98)[lVar3 * 0xc] = 1;
  pbVar4 = (decltype(pbVar4))lift_load(&DAT_00d50d00, 0, 8);
  puVar7 = (uint *)(&DAT_00d50ba8 + lVar3 * 0xc);
  uVar1 = *puVar7 + 1 & 0xffffff;
  *puVar7 = uVar1;
  if (pbVar4 == (byte *)0x0) {
    *(uint64_t *)&DAT_00d50d00 = (uint64_t)pbVar6;
    *(uint64_t *)&DAT_00d50d08 = (uint64_t)(pbVar6);
    *(undefined8 *)(&DAT_00d50b90 + lVar3 * 0x30) = 0;
  }
  else {
    *(byte **)(lift_load(&DAT_00d50d08, 0, 8) + 8) = pbVar6;
    pbVar4 = (byte *)(pbVar6);
    *(byte **)(&DAT_00d50b90 + lVar3 * 0x30) = (byte *)lift_load(&DAT_00d50d08, 0, 8);
    *(uint64_t *)&DAT_00d50d08 = (uint64_t)(pbVar4);
    uVar1 = *puVar7;
  }
  *(undefined8 *)(&DAT_00d50b88 + lVar3 * 0x30) = 0;
  return (uint)*pbVar6 | uVar1 << 8;
}


static lift_fn_register lift_reg_pspSasPlay(0x4c9ab4UL, (void *)static_cast<uint (*)(undefined8)>(&pspSasPlay));
