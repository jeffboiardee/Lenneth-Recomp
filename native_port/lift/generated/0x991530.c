#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_term @ 0x991530

void lift_c_jpeg_mem_term(void) LIFT_C_LABEL("jpeg_mem_term");
void lift_c_jpeg_mem_term(void)

{
  return;
}

static lift_fn_register lift_reg_lift_c_jpeg_mem_term_891530(0x891530UL, (void *)static_cast<void (*)()>(&lift_c_jpeg_mem_term));
