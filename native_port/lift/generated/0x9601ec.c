#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_data @ 0x9601ec

void lift_c_png_read_data(long param_1) LIFT_C_LABEL("png_read_data");
void lift_c_png_read_data(long param_1)

{
  if (*(void **)(param_1 + 0x138) == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Call to NULL read function");
  }
  lift_icall((void *)(param_1 + 0x138));
  return;
}


