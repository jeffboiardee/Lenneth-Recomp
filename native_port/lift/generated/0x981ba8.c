#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_destroy @ 0x981ba8

void lift_c_jpeg_destroy(long param_1) LIFT_C_LABEL("jpeg_destroy");
void lift_c_jpeg_destroy(long param_1)

{
  if (*(long *)(param_1 + 8) != 0) {
    lift_icall((void *)(*(long *)(param_1 + 8) + 0x50), (param_1 + 8));
  }
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_destroy_881ba8(0x881ba8UL, (void *)static_cast<void (*)(long)>(&lift_c_jpeg_destroy));
