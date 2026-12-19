#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_info_struct @ 0x9515f8

void lift_c_png_destroy_info_struct(long param_1,undefined8 *param_2) LIFT_C_LABEL("png_destroy_info_struct");
void lift_c_png_destroy_info_struct(long param_1,undefined8 *param_2)

{
  void *__s;
  
  if (((param_1 == 0) || (param_2 == (undefined8 *)0x0)) ||
     (__s = (void *)*param_2, __s == (void *)0x0)) {
    return;
  }
  *param_2 = 0;
  png_free_data(param_1,__s,0x7fff,0xffffffff);
  memset(__s,0,0x158);
  png_free(param_1,__s);
  return;
}

static lift_fn_register lift_reg_lift_c_png_destroy_info_struct_8515f8(0x8515f8UL, (void *)static_cast<void (*)(long, undefined8 *)>(&lift_c_png_destroy_info_struct));
