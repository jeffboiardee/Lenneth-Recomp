#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_calloc @ 0x959dcc

void * lift_c_png_calloc(undefined8 param_1,size_t param_2) LIFT_C_LABEL("png_calloc");
void * lift_c_png_calloc(undefined8 param_1,size_t param_2)

{
  void *__s;
  
  __s = (void *)png_malloc();
  if (__s != (void *)0x0) {
    memset(__s,0,param_2);
  }
  return __s;
}


