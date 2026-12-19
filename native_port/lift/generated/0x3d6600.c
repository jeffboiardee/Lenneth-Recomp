#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free_jmpbuf @ 0x3d6600

void png_free_jmpbuf(void)

{
  lift_icall((void *)&PTR_png_free_jmpbuf_00bbeb90);
  return;
}


static lift_fn_register lift_reg_png_free_jmpbuf(0x2d6600UL, (void *)static_cast<void (*)()>(&png_free_jmpbuf));
