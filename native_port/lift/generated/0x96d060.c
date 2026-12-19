#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_bKGD @ 0x96d060

void lift_c_png_set_bKGD(long param_1,long param_2,undefined8 *param_3) LIFT_C_LABEL("png_set_bKGD");
void lift_c_png_set_bKGD(long param_1,long param_2,undefined8 *param_3)

{
  if ((param_2 != 0 && param_3 != (undefined8 *)0x0) && (param_1 != 0)) {
    *(undefined8 *)(param_2 + 0xca) = *param_3;
    *(undefined2 *)(param_2 + 0xd2) = *(undefined2 *)(param_3 + 1);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x20;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_bKGD_86d060(0x86d060UL, (void *)static_cast<void (*)(long, long, undefined8 *)>(&lift_c_png_set_bKGD));
