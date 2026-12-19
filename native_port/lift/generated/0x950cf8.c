#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_reset_crc @ 0x950cf8

void lift_c_png_reset_crc(long param_1) LIFT_C_LABEL("png_reset_crc");
void lift_c_png_reset_crc(long param_1)

{
  undefined4 uVar1;
  
  uVar1 = (decltype(uVar1))crc32(0,0,0);
  *(undefined4 *)(param_1 + 0x294) = uVar1;
  return;
}

static lift_fn_register lift_reg_lift_c_png_reset_crc_850cf8(0x850cf8UL, (void *)static_cast<void (*)(long)>(&lift_c_png_reset_crc));
