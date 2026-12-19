#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_correct @ 0x955b20

ulong lift_c_png_gamma_correct(long param_1,undefined4 param_2,undefined4 param_3) LIFT_C_LABEL("png_gamma_correct");
ulong lift_c_png_gamma_correct(long param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  ulong uVar2;
  
  if (*(char *)(param_1 + 0x2b0) == '\b') {
    bVar1 = png_gamma_8bit_correct(param_2,param_3);
    return (ulong)bVar1;
  }
  uVar2 = (decltype(uVar2))png_gamma_16bit_correct();
  return uVar2;
}

static lift_fn_register lift_reg_lift_c_png_gamma_correct_855b20(0x855b20UL, (void *)static_cast<ulong (*)(long, undefined4, undefined4)>(&lift_c_png_gamma_correct));
