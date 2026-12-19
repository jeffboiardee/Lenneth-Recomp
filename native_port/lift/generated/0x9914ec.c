#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_get_large @ 0x9914ec

void lift_c_jpeg_get_large(undefined8 param_1,size_t param_2) LIFT_C_LABEL("jpeg_get_large");
void lift_c_jpeg_get_large(undefined8 param_1,size_t param_2)

{
  malloc(param_2);
  return;
}


