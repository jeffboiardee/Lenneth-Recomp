#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_sig_cmp @ 0x950c58

unsigned long lift_c_png_sig_cmp(long param_1,ulong param_2,size_t param_3) LIFT_C_LABEL("png_sig_cmp");
unsigned long lift_c_png_sig_cmp(long param_1,ulong param_2,size_t param_3)

{
  int iVar1;
  undefined8 local_10;
  long local_8;
  
  local_10 = (decltype(local_10))lift_load(&DAT_00950cf0, 0, 8);
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_3 < 9) {
    if (param_3 != 0) goto LAB_00950c90;
  }
  else {
    param_3 = 8;
LAB_00950c90:
    if (param_2 < 8) {
      if (8 < param_3 + param_2) {
        param_3 = 8 - param_2;
      }
      iVar1 = memcmp((void *)(param_1 + param_2),(void *)((long)&local_10 + param_2),param_3);
      goto LAB_00950cb0;
    }
  }
  iVar1 = -1;
LAB_00950cb0:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

static lift_fn_register lift_reg_lift_c_png_sig_cmp_850c58(0x850c58UL, (void *)static_cast<unsigned long (*)(long, ulong, size_t)>(&lift_c_png_sig_cmp));
