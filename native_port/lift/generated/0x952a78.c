#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_fp_string @ 0x952a78

ulong lift_c_png_check_fp_string(long param_1,long param_2) LIFT_C_LABEL("png_check_fp_string");
ulong lift_c_png_check_fp_string(long param_1,long param_2)

{
  ulong uVar1;
  uint local_c;
  long local_8;
  
  local_c = 0;
  local_8 = 0;
  uVar1 = (decltype(uVar1))png_check_fp_number(param_1,param_2,&local_c,&local_8);
  if (((int)uVar1 != 0) &&
     ((local_8 == param_2 || (uVar1 = 0, *(char *)(param_1 + local_8) == '\0')))) {
    uVar1 = (ulong)local_c;
  }
  return uVar1;
}

static lift_fn_register lift_reg_lift_c_png_check_fp_string_852a78(0x852a78UL, (void *)static_cast<ulong (*)(long, long)>(&lift_c_png_check_fp_string));
