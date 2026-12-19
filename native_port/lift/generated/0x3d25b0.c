#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_chunk_header @ 0x3d25b0

void png_read_chunk_header(void)

{
  lift_icall((void *)&PTR_png_read_chunk_header_00bbcb68);
  return;
}


static lift_fn_register lift_reg_png_read_chunk_header(0x2d25b0UL, (void *)static_cast<void (*)()>(&png_read_chunk_header));
