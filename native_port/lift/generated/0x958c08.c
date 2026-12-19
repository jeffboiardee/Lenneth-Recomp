#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_rowbytes @ 0x958c08

undefined8 lift_c_png_get_rowbytes(long param_1,long param_2) LIFT_C_LABEL("png_get_rowbytes");
undefined8 lift_c_png_get_rowbytes(long param_1,long param_2)

{
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  return *(undefined8 *)(param_2 + 0x10);
}

static lift_fn_register lift_reg_lift_c_png_get_rowbytes_858c08(0x858c08UL, (void *)static_cast<undefined8 (*)(long, long)>(&lift_c_png_get_rowbytes));
