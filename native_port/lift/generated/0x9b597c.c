#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// crc32 @ 0x9b597c

uint lift_c_crc32(uint param_1,uint *param_2,uint param_3) LIFT_C_LABEL("crc32");
uint lift_c_crc32(uint param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar4;
  uint *puVar3;
  
  if (param_2 == (uint *)0x0) {
    return 0;
  }
  param_1 = ~param_1;
  while( true ) {
    if (param_3 == 0) goto LAB_009b59c8;
    if (((ulong)param_2 & 3) == 0) break;
    param_3 = param_3 - 1;
    param_1 = *(uint *)(&DAT_00a6b670 + (ulong)((param_1 ^ (byte)*(byte *)param_2) & 0xff) * 4) ^
              param_1 >> 8;
    param_2 = (uint *)((long)param_2 + 1);
  }
  puVar3 = (uint *)(param_2);
  if (0x1f < param_3) {
    puVar3 = (uint *)((long)param_2 + ((ulong)(param_3 - 0x20) & 0xffffffe0) + 0x20);
    do {
      puVar2 = (uint *)(param_2 + 8);
      param_1 = param_1 ^ *param_2;
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)param_1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(param_1 >> 0x18) * 4) ^ param_2[1] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(param_1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(param_1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[2] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[3] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[4] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[5] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[6] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      uVar1 = *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
              *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^ param_2[7] ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
              *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      param_1 = *(uint *)(&DAT_00a6b670 + (ulong)(uVar1 >> 0x18) * 4) ^
                *(uint *)(&DAT_00a6c270 + (ulong)(byte)uVar1 * 4) ^
                *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 8) & 0xff) + 0x200) * 4) ^
                *(uint *)(&DAT_00a6b670 + (((ulong)(uVar1 >> 0x10) & 0xff) + 0x100) * 4);
      param_2 = puVar2;
    } while (puVar2 != puVar3);
    param_3 = param_3 & 0x1f;
  }
  puVar2 = (uint *)(puVar3);
  if (3 < param_3) {
    puVar2 = (uint *)((long)puVar3 + ((ulong)(param_3 - 4) & 0xfffffffc) + 4);
    do {
      puVar4 = (uint *)(puVar3 + 1);
      param_1 = param_1 ^ *puVar3;
      param_1 = *(uint *)(&DAT_00a6b670 + (ulong)(param_1 >> 0x18) * 4) ^
                *(uint *)(&DAT_00a6c270 + (ulong)(byte)param_1 * 4) ^
                *(uint *)(&DAT_00a6b670 + (((ulong)(param_1 >> 8) & 0xff) + 0x200) * 4) ^
                *(uint *)(&DAT_00a6b670 + (((ulong)(param_1 >> 0x10) & 0xff) + 0x100) * 4);
      puVar3 = (uint *)(puVar4);
    } while (puVar4 != puVar2);
    param_3 = param_3 & 3;
  }
  if (((param_3 != 0) &&
      (param_1 = *(uint *)(&DAT_00a6b670 + (ulong)((param_1 ^ *(unsigned char *)puVar2) & 0xff) * 4) ^
                 param_1 >> 8, param_3 != 1)) &&
     (param_1 = *(uint *)(&DAT_00a6b670 +
                         (ulong)((*(byte *)((long)puVar2 + 1) ^ param_1) & 0xff) * 4) ^ param_1 >> 8
     , param_3 != 2)) {
    param_1 = *(uint *)(&DAT_00a6b670 + (ulong)((*(byte *)((long)puVar2 + 2) ^ param_1) & 0xff) * 4)
              ^ param_1 >> 8;
  }
LAB_009b59c8:
  return ~param_1;
}

static lift_fn_register lift_reg_lift_c_crc32_8b597c(0x8b597cUL, (void *)static_cast<uint (*)(uint, uint *, uint)>(&lift_c_crc32));
