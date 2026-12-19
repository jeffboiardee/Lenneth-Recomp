#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_free_large @ 0x9914f4

void lift_c_jpeg_free_large(undefined8 param_1,void *param_2) LIFT_C_LABEL("jpeg_free_large");
void lift_c_jpeg_free_large(undefined8 param_1,void *param_2)

{
  free(param_2);
  return;
}


