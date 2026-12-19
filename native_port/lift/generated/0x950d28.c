#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_calculate_crc @ 0x950d28

void lift_c_png_calculate_crc(long param_1,long param_2,ulong param_3) LIFT_C_LABEL("png_calculate_crc");
void lift_c_png_calculate_crc(long param_1,long param_2,ulong param_3)

{
  ulong uVar1;
  ulong uVar2;
  
  if ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) == 0) {
    if ((*(uint *)(param_1 + 0x168) >> 0xb & 1) != 0) {
      return;
    }
  }
  else if ((*(uint *)(param_1 + 0x168) & 0x300) == 0x300) {
    return;
  }
  if (param_3 != 0) {
    uVar1 = (ulong)*(uint *)(param_1 + 0x294);
    do {
      while ((int)param_3 != 0) {
        uVar2 = param_3 & 0xffffffff;
        uVar1 = (decltype(uVar1))crc32(uVar1,param_2,param_3 & 0xffffffff);
        param_3 = param_3 - uVar2;
        param_2 = param_2 + uVar2;
        if (param_3 == 0) goto LAB_00950da4;
      }
      uVar1 = (decltype(uVar1))crc32(uVar1,param_2,0xffffffff);
      param_3 = param_3 - 0xffffffff;
      param_2 = param_2 + 0xffffffff;
    } while (param_3 != 0);
LAB_00950da4:
    *(int *)(param_1 + 0x294) = (int)uVar1;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_calculate_crc_850d28(0x850d28UL, (void *)static_cast<void (*)(long, long, ulong)>(&lift_c_png_calculate_crc));
