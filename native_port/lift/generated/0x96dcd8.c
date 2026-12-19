#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_pHYs @ 0x96dcd8

void lift_c_png_set_pHYs(long param_1,long param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5
                 ) LIFT_C_LABEL("png_set_pHYs");
void lift_c_png_set_pHYs(long param_1,long param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5
                 )

{
  if ((param_1 != 0) && (param_2 != 0)) {
    *(undefined4 *)(param_2 + 0xe0) = param_3;
    *(undefined4 *)(param_2 + 0xe4) = param_4;
    *(undefined1 *)(param_2 + 0xe8) = param_5;
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x80;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_pHYs_86dcd8(0x86dcd8UL, (void *)static_cast<void (*)(long, long, undefined4, undefined4, undefined1)>(&lift_c_png_set_pHYs));
