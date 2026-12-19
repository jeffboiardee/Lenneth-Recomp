#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc @ 0x959d8c

long lift_c_png_malloc(long param_1) LIFT_C_LABEL("png_malloc");
long lift_c_png_malloc(long param_1)

{
  long lVar1;
  
  if (param_1 == 0) {
    lVar1 = 0;
  }
  else {
    lVar1 = (decltype(lVar1))png_malloc_base();
    if (lVar1 == 0) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"Out of memory");
    }
  }
  return lVar1;
}

static lift_fn_register lift_reg_lift_c_png_malloc_859d8c(0x859d8cUL, (void *)static_cast<long (*)(long)>(&lift_c_png_malloc));
