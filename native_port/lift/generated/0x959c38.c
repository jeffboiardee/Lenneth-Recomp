#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_array @ 0x959c38

undefined8 lift_c_png_malloc_array(undefined8 param_1,int param_2,ulong param_3) LIFT_C_LABEL("png_malloc_array");
undefined8 lift_c_png_malloc_array(undefined8 param_1,int param_2,ulong param_3)

{
  ulong uVar1;
  undefined8 uVar2;
  
  if ((param_2 < 1) || (param_3 == 0)) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal error: array alloc");
  }
  uVar1 = 0;
  if (param_3 != 0) {
    uVar1 = 0xffffffffffffffff / param_3;
  }
  if (uVar1 < (ulong)(long)param_2) {
    return 0;
  }
  uVar2 = (decltype(uVar2))png_malloc_base(param_1,(long)param_2 * param_3);
  return uVar2;
}


