#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_interlace_handling @ 0x96eee0

undefined8 lift_c_png_set_interlace_handling(long param_1) LIFT_C_LABEL("png_set_interlace_handling");
undefined8 lift_c_png_set_interlace_handling(long param_1)

{
  if ((param_1 == 0) || (*(char *)(param_1 + 0x2ac) == '\0')) {
    return 1;
  }
  *(uint *)(param_1 + 0x16c) = *(uint *)(param_1 + 0x16c) | 2;
  return 7;
}


