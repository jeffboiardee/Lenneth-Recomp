#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_finish_IDAT @ 0x96c934

void lift_c_png_read_finish_IDAT(long param_1) LIFT_C_LABEL("png_read_finish_IDAT");
void lift_c_png_read_finish_IDAT(long param_1)

{
  int iVar1;
  
  if ((*(uint *)(param_1 + 0x168) >> 3 & 1) == 0) {
    png_read_IDAT_data(param_1,0,0);
    *(undefined8 *)(param_1 + 400) = 0;
    if ((*(uint *)(param_1 + 0x168) >> 3 & 1) == 0) {
      *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) | 8;
      *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 8;
      iVar1 = *(int *)(param_1 + 0x170);
      goto joined_r0x0096c9a8;
    }
  }
  iVar1 = *(int *)(param_1 + 0x170);
joined_r0x0096c9a8:
  if (iVar1 == 0x49444154) {
    *(undefined8 *)(param_1 + 0x178) = 0;
    *(undefined4 *)(param_1 + 0x180) = 0;
    *(undefined4 *)(param_1 + 0x170) = 0;
    png_crc_finish(param_1,*(undefined4 *)(param_1 + 0x290));
    return;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_finish_IDAT_86c934(0x86c934UL, (void *)static_cast<void (*)(long)>(&lift_c_png_read_finish_IDAT));
