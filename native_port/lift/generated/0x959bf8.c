#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_base @ 0x959bf8

void * lift_c_png_malloc_base(long param_1,size_t param_2) LIFT_C_LABEL("png_malloc_base");
void * lift_c_png_malloc_base(long param_1,size_t param_2)

{
  void *pvVar1;
  
  if (param_2 == 0) {
    return (void *)0x0;
  }
  if ((param_1 == 0) || (*(void **)(param_1 + 0x460) == (void *)0x0)) {
    pvVar1 = malloc(param_2);
    return pvVar1;
  }
  pvVar1 = (void *)lift_icall((void *)(param_1 + 0x460));
  return pvVar1;
}

static lift_fn_register lift_reg_lift_c_png_malloc_base_859bf8(0x859bf8UL, (void *)static_cast<void * (*)(long, size_t)>(&lift_c_png_malloc_base));
