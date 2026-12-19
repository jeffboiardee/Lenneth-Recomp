#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_warn @ 0x959e48

long lift_c_png_malloc_warn(long param_1) LIFT_C_LABEL("png_malloc_warn");
long lift_c_png_malloc_warn(long param_1)

{
  long lVar1;
  
  if (param_1 == 0) {
    lVar1 = 0;
  }
  else {
    lVar1 = (decltype(lVar1))png_malloc_base();
    if (lVar1 == 0) {
      png_warning(param_1,"Out of memory");
    }
  }
  return lVar1;
}

static lift_fn_register lift_reg_lift_c_png_malloc_warn_859e48(0x859e48UL, (void *)static_cast<long (*)(long)>(&lift_c_png_malloc_warn));
