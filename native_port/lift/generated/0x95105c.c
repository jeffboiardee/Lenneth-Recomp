#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_info_struct @ 0x95105c

void * lift_c_png_create_info_struct(long param_1) LIFT_C_LABEL("png_create_info_struct");
void * lift_c_png_create_info_struct(long param_1)

{
  void *__s;
  
  if ((param_1 == 0) || (__s = (void *)png_malloc_base(param_1,0x158), __s == (void *)0x0)) {
    return (void *)0x0;
  }
  memset(__s,0,0x158);
  return __s;
}

static lift_fn_register lift_reg_lift_c_png_create_info_struct_85105c(0x85105cUL, (void *)static_cast<void * (*)(long)>(&lift_c_png_create_info_struct));
