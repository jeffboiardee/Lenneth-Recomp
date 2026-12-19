#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_chunk_name @ 0x96bac8

void lift_c_png_check_chunk_name(undefined8 param_1,undefined8 param_2) LIFT_C_LABEL("png_check_chunk_name");
void lift_c_png_check_chunk_name(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  
  uVar1 = (uint)(ulong)param_2 & 0xff;
  if ((5 < uVar1 - 0x5b) && (uVar1 - 0x41 < 0x3a)) {
    uVar1 = (uint)((ulong)param_2 >> 8) & 0xff;
    if ((5 < uVar1 - 0x5b) && (uVar1 - 0x41 < 0x3a)) {
      uVar1 = (uint)((ulong)param_2 >> 0x10) & 0xff;
      if ((5 < uVar1 - 0x5b) && (uVar1 - 0x41 < 0x3a)) {
        uVar1 = (uint)(ulong)param_2 >> 0x18;
        if ((5 < uVar1 - 0x5b) && (uVar1 - 0x41 < 0x3a)) {
          return;
        }
      }
    }
  }
                    /* WARNING: Subroutine does not return */
  png_chunk_error(param_1,"invalid chunk type");
}

static lift_fn_register lift_reg_lift_c_png_check_chunk_name_86bac8(0x86bac8UL, (void *)static_cast<void (*)(undefined8, undefined8)>(&lift_c_png_check_chunk_name));
