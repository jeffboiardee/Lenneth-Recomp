#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_get_small @ 0x9914dc

void lift_c_jpeg_get_small(undefined8 param_1,size_t param_2) LIFT_C_LABEL("jpeg_get_small");
void lift_c_jpeg_get_small(undefined8 param_1,size_t param_2)

{
  malloc(param_2);
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_get_small_8914dc(0x8914dcUL, (void *)static_cast<void (*)(undefined8, size_t)>(&lift_c_jpeg_get_small));
