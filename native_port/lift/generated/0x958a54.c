#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_error_fn @ 0x958a54

void lift_c_png_set_error_fn(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4) LIFT_C_LABEL("png_set_error_fn");
void lift_c_png_set_error_fn(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  if (param_1 != 0) {
    *(undefined8 *)(param_1 + 0x128) = param_2;
    *(undefined8 *)(param_1 + 0x118) = param_3;
    *(undefined8 *)(param_1 + 0x120) = param_4;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_error_fn_858a54(0x858a54UL, (void *)static_cast<void (*)(long, undefined8, undefined8, undefined8)>(&lift_c_png_set_error_fn));
