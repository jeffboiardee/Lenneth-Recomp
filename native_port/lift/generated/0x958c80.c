#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_color_type @ 0x958c80

undefined1 lift_c_png_get_color_type(long param_1,long param_2) LIFT_C_LABEL("png_get_color_type");
undefined1 lift_c_png_get_color_type(long param_1,long param_2)

{
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  return *(undefined1 *)(param_2 + 0x25);
}


