#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_sBIT @ 0x96de14

void lift_c_png_set_sBIT(long param_1,long param_2,undefined4 *param_3) LIFT_C_LABEL("png_set_sBIT");
void lift_c_png_set_sBIT(long param_1,long param_2,undefined4 *param_3)

{
  if ((param_2 != 0 && param_3 != (undefined4 *)0x0) && (param_1 != 0)) {
    *(undefined4 *)(param_2 + 0xb0) = *param_3;
    *(undefined1 *)(param_2 + 0xb4) = *(undefined1 *)(param_3 + 1);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 2;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_sBIT_86de14(0x86de14UL, (void *)static_cast<void (*)(long, long, undefined4 *)>(&lift_c_png_set_sBIT));
