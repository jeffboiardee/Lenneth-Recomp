#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_io_ptr @ 0x951660

undefined8 lift_c_png_get_io_ptr(long param_1) LIFT_C_LABEL("png_get_io_ptr");
undefined8 lift_c_png_get_io_ptr(long param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined8 *)(param_1 + 0x140);
}

static lift_fn_register lift_reg_lift_c_png_get_io_ptr_851660(0x851660UL, (void *)static_cast<undefined8 (*)(long)>(&lift_c_png_get_io_ptr));
