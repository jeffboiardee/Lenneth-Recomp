#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_packing @ 0x96ee70

void lift_c_png_set_packing(long param_1) LIFT_C_LABEL("png_set_packing");
void lift_c_png_set_packing(long param_1)

{
  if ((param_1 != 0) && (*(byte *)(param_1 + 0x2b0) < 8)) {
    *(undefined1 *)(param_1 + 0x2b1) = 8;
    *(uint *)(param_1 + 0x16c) = *(uint *)(param_1 + 0x16c) | 4;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_packing_86ee70(0x86ee70UL, (void *)static_cast<void (*)(long)>(&lift_c_png_set_packing));
