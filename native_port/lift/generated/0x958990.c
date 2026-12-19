#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_longjmp_fn @ 0x958990

long lift_c_png_set_longjmp_fn(long param_1,undefined8 param_2,ulong param_3) LIFT_C_LABEL("png_set_longjmp_fn");
long lift_c_png_set_longjmp_fn(long param_1,undefined8 param_2,ulong param_3)

{
  long lVar1;
  ulong uVar2;
  
  if (param_1 == 0) {
    return 0;
  }
  lVar1 = *(long *)(param_1 + 0x108);
  if (lVar1 == 0) {
    *(undefined8 *)(param_1 + 0x110) = 0;
    if (param_3 < 0x101) {
      *(long *)(param_1 + 0x108) = param_1;
      lVar1 = param_1;
    }
    else {
      lVar1 = (decltype(lVar1))png_malloc_warn(param_1,param_3);
      *(long *)(param_1 + 0x108) = lVar1;
      if (lVar1 == 0) {
        return 0;
      }
      *(ulong *)(param_1 + 0x110) = param_3;
    }
  }
  else {
    uVar2 = *(ulong *)(param_1 + 0x110);
    if ((uVar2 == 0) && (uVar2 = 0x100, lVar1 != param_1)) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"Libpng jmp_buf still allocated");
    }
    if (uVar2 != param_3) {
      png_warning(param_1,"Application jmp_buf size changed");
      return 0;
    }
  }
  *(undefined8 *)(param_1 + 0x100) = param_2;
  return lVar1;
}

static lift_fn_register lift_reg_lift_c_png_set_longjmp_fn_858990(0x858990UL, (void *)static_cast<long (*)(long, undefined8, ulong)>(&lift_c_png_set_longjmp_fn));
