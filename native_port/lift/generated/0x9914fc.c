#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_available @ 0x9914fc

undefined8 lift_c_jpeg_mem_available(undefined8 param_1,undefined8 param_2,undefined8 param_3) LIFT_C_LABEL("jpeg_mem_available");
undefined8 lift_c_jpeg_mem_available(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  return param_3;
}

static lift_fn_register lift_reg_lift_c_jpeg_mem_available_8914fc(0x8914fcUL, (void *)static_cast<undefined8 (*)(undefined8, undefined8, undefined8)>(&lift_c_jpeg_mem_available));
