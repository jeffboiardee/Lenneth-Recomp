#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_check_palette_indexes @ 0x96fce4

void lift_c_png_do_check_palette_indexes(long param_1,int *param_2) LIFT_C_LABEL("png_do_check_palette_indexes");
void lift_c_png_do_check_palette_indexes(long param_1,int *param_2)

{
  byte *pbVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  
  if (((int)(uint)*(ushort *)(param_1 + 0x2a0) <
       1 << (ulong)(*(byte *)((long)param_2 + 0x11) & 0x1f)) && (*(ushort *)(param_1 + 0x2a0) != 0))
  {
    pbVar5 = (byte *)(*(byte **)(param_1 + 0x260));
    pbVar1 = (byte *)(pbVar5 + *(long *)(param_2 + 2));
    uVar2 = -((uint)*(byte *)((long)param_2 + 0x13) * *param_2) & 7;
    switch((uint)*(byte *)((long)param_2 + 0x11)) {
    case 1:
      if (pbVar5 < pbVar1) {
        do {
          if ((int)(uint)*pbVar1 >> uVar2 != 0) {
            *(undefined4 *)(param_1 + 0x2a4) = 1;
          }
          pbVar1 = (byte *)(pbVar1 + -1);
          uVar2 = 0;
        } while (pbVar1 != pbVar5);
        return;
      }
      break;
    case 2:
      if (pbVar5 < pbVar1) {
        uVar4 = *(uint *)(param_1 + 0x2a4);
        do {
          uVar3 = (int)(uint)*pbVar1 >> uVar2;
          uVar6 = uVar3 & 3;
          if ((int)uVar4 < (int)uVar6) {
            *(uint *)(param_1 + 0x2a4) = uVar6;
            uVar3 = (int)(uint)*pbVar1 >> uVar2;
            uVar4 = uVar6;
          }
          uVar6 = uVar3 >> 2 & 3;
          if ((int)uVar4 < (int)uVar6) {
            *(uint *)(param_1 + 0x2a4) = uVar6;
            uVar3 = (int)(uint)*pbVar1 >> uVar2;
            uVar4 = uVar6;
          }
          uVar6 = uVar3 >> 4 & 3;
          if ((int)uVar4 < (int)uVar6) {
            *(uint *)(param_1 + 0x2a4) = uVar6;
            uVar3 = (int)(uint)*pbVar1 >> uVar2;
            uVar4 = uVar6;
          }
          uVar3 = (int)uVar3 >> 6;
          if ((int)uVar4 < (int)uVar3) {
            *(uint *)(param_1 + 0x2a4) = uVar3;
            uVar4 = uVar3;
          }
          pbVar1 = (byte *)(pbVar1 + -1);
          uVar2 = 0;
        } while (pbVar1 != pbVar5);
        return;
      }
      break;
    case 4:
      if (pbVar5 < pbVar1) {
        uVar4 = *(uint *)(param_1 + 0x2a4);
        do {
          uVar3 = (int)(uint)*pbVar1 >> uVar2;
          uVar6 = uVar3 & 0xf;
          if ((int)uVar4 < (int)uVar6) {
            *(uint *)(param_1 + 0x2a4) = uVar6;
            uVar3 = (int)(uint)*pbVar1 >> uVar2;
            uVar4 = uVar6;
          }
          uVar3 = (int)uVar3 >> 4;
          if ((int)uVar4 < (int)uVar3) {
            *(uint *)(param_1 + 0x2a4) = uVar3;
            uVar4 = uVar3;
          }
          pbVar1 = (byte *)(pbVar1 + -1);
          uVar2 = 0;
        } while (pbVar1 != pbVar5);
        return;
      }
      break;
    case 8:
      if (pbVar5 < pbVar1) {
        uVar2 = *(uint *)(param_1 + 0x2a4);
        do {
          if ((int)uVar2 < (int)(uint)*pbVar1) {
            uVar2 = (uint)*pbVar1;
            *(uint *)(param_1 + 0x2a4) = uVar2;
          }
          pbVar1 = (byte *)(pbVar1 + -1);
        } while (pbVar1 != pbVar5);
        return;
      }
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_check_palette_indexes_86fce4(0x86fce4UL, (void *)static_cast<void (*)(long, int *)>(&lift_c_png_do_check_palette_indexes));
