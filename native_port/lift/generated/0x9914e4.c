#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_free_small @ 0x9914e4

void lift_c_jpeg_free_small(undefined8 param_1,void *param_2) LIFT_C_LABEL("jpeg_free_small");
void lift_c_jpeg_free_small(undefined8 param_1,void *param_2)

{
  free(param_2);
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_free_small_8914e4(0x8914e4UL, (void *)static_cast<void (*)(undefined8, void *)>(&lift_c_jpeg_free_small));
