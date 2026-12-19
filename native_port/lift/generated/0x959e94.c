#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free_default @ 0x959e94

void lift_c_png_free_default(long param_1,void *param_2) LIFT_C_LABEL("png_free_default");
void lift_c_png_free_default(long param_1,void *param_2)

{
  if ((param_1 == 0) || (param_2 == (void *)0x0)) {
    return;
  }
  free(param_2);
  return;
}

static lift_fn_register lift_reg_lift_c_png_free_default_859e94(0x859e94UL, (void *)static_cast<void (*)(long, void *)>(&lift_c_png_free_default));
