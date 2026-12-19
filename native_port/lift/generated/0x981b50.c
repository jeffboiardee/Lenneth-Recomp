#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_abort @ 0x981b50

void lift_c_jpeg_abort(long param_1) LIFT_C_LABEL("jpeg_abort");
void lift_c_jpeg_abort(long param_1)

{
  if (*(long *)(param_1 + 8) != 0) {
    lift_icall((void *)(*(long *)(param_1 + 8) + 0x48), param_1,1);
    if (*(int *)(param_1 + 0x20) != 0) {
      *(undefined8 *)(param_1 + 0x198) = 0;
      *(undefined4 *)(param_1 + 0x24) = 200;
      return;
    }
    *(undefined4 *)(param_1 + 0x24) = 100;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_abort_881b50(0x881b50UL, (void *)static_cast<void (*)(long)>(&lift_c_jpeg_abort));
