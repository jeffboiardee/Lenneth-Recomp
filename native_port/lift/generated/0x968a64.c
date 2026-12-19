#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_read @ 0x968a64

void lift_c_png_crc_read(long param_1,undefined8 param_2,undefined4 param_3) LIFT_C_LABEL("png_crc_read");
void lift_c_png_crc_read(long param_1,undefined8 param_2,undefined4 param_3)

{
  if (param_1 == 0) {
    return;
  }
  png_read_data(param_1,param_2,param_3);
  png_calculate_crc(param_1,param_2,param_3);
  return;
}

static lift_fn_register lift_reg_lift_c_png_crc_read_868a64(0x868a64UL, (void *)static_cast<void (*)(long, undefined8, undefined4)>(&lift_c_png_crc_read));
