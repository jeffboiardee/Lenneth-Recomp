#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_init @ 0x991528

undefined8 lift_c_jpeg_mem_init(void) LIFT_C_LABEL("jpeg_mem_init");
undefined8 lift_c_jpeg_mem_init(void)

{
  return 0;
}

static lift_fn_register lift_reg_lift_c_jpeg_mem_init_891528(0x891528UL, (void *)static_cast<undefined8 (*)()>(&lift_c_jpeg_mem_init));
