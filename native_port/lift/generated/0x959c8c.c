#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_realloc_array @ 0x959c8c

void * lift_c_png_realloc_array(undefined8 param_1,void *param_2,int param_3,int param_4,ulong param_5) LIFT_C_LABEL("png_realloc_array");
void * lift_c_png_realloc_array(undefined8 param_1,void *param_2,int param_3,int param_4,ulong param_5)

{
  ulong uVar1;
  void *__dest;
  size_t __n;
  
  if (((param_4 < 1 || param_5 == 0) || (param_3 < 0)) ||
     ((0 < param_3 && (param_2 == (void *)0x0)))) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal error: array realloc");
  }
  if (param_4 <= 0x7fffffff - param_3) {
    uVar1 = 0;
    if (param_5 != 0) {
      uVar1 = 0xffffffffffffffff / param_5;
    }
    if ((ulong)(long)(param_3 + param_4) <= uVar1) {
      __dest = (void *)png_malloc_base(param_1,(long)(param_3 + param_4) * param_5);
      if (__dest != (void *)0x0) {
        __n = 0;
        if (param_3 != 0) {
          __n = (long)param_3 * param_5;
          memcpy(__dest,param_2,__n);
        }
        memset((void *)((long)__dest + __n),0,(long)param_4 * param_5);
        return __dest;
      }
    }
  }
  return (void *)0x0;
}

static lift_fn_register lift_reg_lift_c_png_realloc_array_859c8c(0x859c8cUL, (void *)static_cast<void * (*)(undefined8, void *, int, int, ulong)>(&lift_c_png_realloc_array));
