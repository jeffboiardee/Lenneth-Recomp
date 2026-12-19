#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_benign_error @ 0x958880

void lift_c_png_chunk_benign_error(long param_1) LIFT_C_LABEL("png_chunk_benign_error");
void lift_c_png_chunk_benign_error(long param_1)

{
  if ((*(uint *)(param_1 + 0x168) >> 0x14 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error();
  }
  png_chunk_warning();
  return;
}

static lift_fn_register lift_reg_lift_c_png_chunk_benign_error_858880(0x858880UL, (void *)static_cast<void (*)(long)>(&lift_c_png_chunk_benign_error));
