#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_tIME @ 0x96e404

void lift_c_png_set_tIME(long param_1,long param_2,undefined8 *param_3) LIFT_C_LABEL("png_set_tIME");
void lift_c_png_set_tIME(long param_1,long param_2,undefined8 *param_3)

{
  if (((param_2 != 0 && param_3 != (undefined8 *)0x0) && (param_1 != 0)) &&
     ((*(uint *)(param_1 + 0x164) >> 9 & 1) == 0)) {
    if (((0xb < (byte)(*(char *)((long)param_3 + 2) - 1U)) ||
        (0x1e < (byte)(*(char *)((long)param_3 + 3) - 1U))) ||
       ((0x17 < *(byte *)((long)param_3 + 4) ||
        ((0x3b < *(byte *)((long)param_3 + 5) || (0x3c < *(byte *)((long)param_3 + 6))))))) {
      png_warning(param_1,"Ignoring invalid time value");
      return;
    }
    *(undefined8 *)(param_2 + 0xa8) = *param_3;
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x200;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_tIME_86e404(0x86e404UL, (void *)static_cast<void (*)(long, long, undefined8 *)>(&lift_c_png_set_tIME));
