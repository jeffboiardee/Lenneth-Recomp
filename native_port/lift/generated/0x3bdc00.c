#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_destroy_decompress @ 0x3bdc00

void thunk_0x3bdc00(void) LIFT_C_LABEL("jpeg_destroy_decompress");
void thunk_0x3bdc00(void)

{
  lift_icall((void *)&PTR_jpeg_destroy_decompress_00bb2690);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bdc00(0x2bdc00UL, (void *)static_cast<void (*)()>(&thunk_0x3bdc00));
