#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_zalloc @ 0x950790

undefined8 png_zalloc(long param_1,ulong param_2,uint param_3)

{
  ulong uVar1;
  undefined8 uVar2;
  
  if (param_1 != 0) {
    uVar1 = 0;
    if ((ulong)param_3 != 0) {
      uVar1 = 0xffffffffffffffff / (ulong)param_3;
    }
    if ((param_2 & 0xffffffff) < uVar1) {
      uVar2 = (decltype(uVar2))png_malloc_warn(param_1,(ulong)param_3 * (param_2 & 0xffffffff));
      return uVar2;
    }
    png_warning(param_1,"Potential overflow in png_zalloc()");
  }
  return 0;
}


static lift_fn_register lift_reg_png_zalloc(0x850790UL, (void *)static_cast<undefined8 (*)(long, ulong, uint)>(&png_zalloc));
