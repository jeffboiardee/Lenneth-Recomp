#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_report @ 0x95889c

void lift_c_png_chunk_report(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_chunk_report");
void lift_c_png_chunk_report(long param_1,undefined8 param_2,int param_3)

{
  if ((*(uint *)(param_1 + 0x164) >> 0xf & 1) != 0) {
    if (param_3 < 2) {
      png_chunk_warning();
      return;
    }
    png_chunk_benign_error();
    return;
  }
  if (param_3 < 1) {
    png_app_warning();
    return;
  }
  png_app_error();
  return;
}

static lift_fn_register lift_reg_lift_c_png_chunk_report_85889c(0x85889cUL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_chunk_report));
