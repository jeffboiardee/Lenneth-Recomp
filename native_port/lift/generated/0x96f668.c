#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_packswap @ 0x96f668

void lift_c_png_do_packswap(long param_1,byte *param_2) LIFT_C_LABEL("png_do_packswap");
void lift_c_png_do_packswap(long param_1,byte *param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  long lVar4;
  undefined *puVar5;
  
  bVar1 = *(byte *)(param_1 + 0x11);
  if (bVar1 < 8) {
    lVar4 = *(long *)(param_1 + 8);
    if (bVar1 == 1) {
      puVar5 = (undefined *)(&DAT_00a67c30);
    }
    else if (bVar1 == 2) {
      puVar5 = (undefined *)(&DAT_00a67d30);
    }
    else {
      if (bVar1 != 4) {
        return;
      }
      puVar5 = (undefined *)(&DAT_00a67e30);
    }
    pbVar2 = (byte *)(param_2);
    if (param_2 < param_2 + lVar4) {
      do {
        pbVar3 = (byte *)(pbVar2 + 1);
        *pbVar2 = puVar5[*pbVar2];
        pbVar2 = (byte *)(pbVar3);
      } while (pbVar3 != param_2 + lVar4);
      return;
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_packswap_86f668(0x86f668UL, (void *)static_cast<void (*)(long, byte *)>(&lift_c_png_do_packswap));
