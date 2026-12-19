#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_longjmp @ 0x958774

void lift_c_png_longjmp(long param_1) LIFT_C_LABEL("png_longjmp");
void lift_c_png_longjmp(long param_1)

{
  if (((param_1 != 0) && (*(void **)(param_1 + 0x100) != (void *)0x0)) &&
     (*(long *)(param_1 + 0x108) != 0)) {
    lift_icall((void *)(param_1 + 0x100));
  }
                    /* WARNING: Subroutine does not return */
  abort();
}

static lift_fn_register lift_reg_lift_c_png_longjmp_858774(0x858774UL, (void *)static_cast<void (*)(long)>(&lift_c_png_longjmp));
