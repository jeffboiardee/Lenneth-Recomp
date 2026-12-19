#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_error @ 0x968c80

bool lift_c_png_crc_error(long param_1) LIFT_C_LABEL("png_crc_error");
bool lift_c_png_crc_error(long param_1)

{
  byte local_8;
  byte local_7;
  byte local_6;
  byte local_5;
  
  if ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) == 0) {
    if ((*(uint *)(param_1 + 0x168) >> 0xb & 1) != 0) goto LAB_00968d00;
  }
  else if ((*(uint *)(param_1 + 0x168) & 0x300) == 0x300) {
LAB_00968d00:
    *(undefined4 *)(param_1 + 0x4e4) = 0x81;
    png_read_data(param_1,&local_8,4);
    return false;
  }
  *(undefined4 *)(param_1 + 0x4e4) = 0x81;
  png_read_data(param_1,&local_8,4);
  return *(int *)(param_1 + 0x294) !=
         (uint)local_7 * 0x10000 + (uint)local_8 * 0x1000000 + (uint)local_5 + (uint)local_6 * 0x100
  ;
}

static lift_fn_register lift_reg_lift_c_png_crc_error_868c80(0x868c80UL, (void *)static_cast<bool (*)(long)>(&lift_c_png_crc_error));
