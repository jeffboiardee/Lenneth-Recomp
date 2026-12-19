#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free @ 0x959ea8

void lift_c_png_free(long param_1,long param_2) LIFT_C_LABEL("png_free");
void lift_c_png_free(long param_1,long param_2)

{
  if ((param_1 != 0) && (param_2 != 0)) {
    if (*(void **)(param_1 + 0x468) == (void *)0x0) {
      png_free_default();
      return;
    }
    lift_icall((void *)(param_1 + 0x468));
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_free_859ea8(0x859ea8UL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_free));
