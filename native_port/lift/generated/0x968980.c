#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_sig @ 0x968980

void lift_c_png_read_sig(long param_1,long param_2) LIFT_C_LABEL("png_read_sig");
void lift_c_png_read_sig(long param_1,long param_2)

{
  byte bVar1;
  int iVar2;
  ulong uVar3;
  
  bVar1 = *(byte *)(param_1 + 0x2b5);
  if (bVar1 < 8) {
    uVar3 = (ulong)bVar1;
    *(undefined4 *)(param_1 + 0x4e4) = 0x11;
    png_read_data(param_1,param_2 + uVar3 + 0x2c,8 - uVar3);
    *(undefined1 *)(param_1 + 0x2b5) = 8;
    iVar2 = png_sig_cmp(param_2 + 0x2c,uVar3,8 - uVar3);
    if (iVar2 != 0) {
      if ((bVar1 < 4) && (iVar2 = png_sig_cmp(param_2 + 0x2c,uVar3,4 - uVar3), iVar2 != 0)) {
                    /* WARNING: Subroutine does not return */
        png_error(param_1,"Not a PNG file");
      }
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"PNG file corrupted by ASCII conversion");
    }
    if (bVar1 < 3) {
      *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 0x1000;
      return;
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_sig_868980(0x868980UL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_read_sig));
