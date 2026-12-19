#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_unknown_handling @ 0x951d10

void lift_c_png_chunk_unknown_handling(undefined8 param_1,undefined4 param_2) LIFT_C_LABEL("png_chunk_unknown_handling");
void lift_c_png_chunk_unknown_handling(undefined8 param_1,undefined4 param_2)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  undefined1 local_4;
  
  local_8 = (undefined1)((uint)param_2 >> 0x18);
  local_7 = (undefined1)((uint)param_2 >> 0x10);
  local_6 = (undefined1)((uint)param_2 >> 8);
  local_5 = (undefined1)param_2;
  local_4 = 0;
  png_handle_as_unknown(param_1,&local_8);
  return;
}

static lift_fn_register lift_reg_lift_c_png_chunk_unknown_handling_851d10(0x851d10UL, (void *)static_cast<void (*)(undefined8, undefined4)>(&lift_c_png_chunk_unknown_handling));
