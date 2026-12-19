#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row @ 0x96c618

void lift_c_png_read_filter_row(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                        int param_5) LIFT_C_LABEL("png_read_filter_row");
void lift_c_png_read_filter_row(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                        int param_5)

{
  undefined1 *puVar1;
  
  if (param_5 - 1U < 4) {
    if (*(long *)(param_1 + 0x4f0) == 0) {
      *(undefined1 **)(param_1 + 0x4f0) = lift_code_addr(LAB_00966610);
      *(undefined1 **)(param_1 + 0x4f8) = lift_code_addr(LAB_00966a98);
      *(undefined1 **)(param_1 + 0x500) = lift_code_addr(LAB_00966f04);
      if ((int)(*(byte *)(param_1 + 0x2b2) + 7) >> 3 == 1) {
        puVar1 = (undefined1 *)(lift_code_addr(LAB_009679ac));
      }
      else {
        puVar1 = (undefined1 *)(lift_code_addr(LAB_00967a40));
      }
      *(undefined1 **)(param_1 + 0x508) = puVar1;
      png_init_filter_functions_neon(param_1);
    }
    lift_icall((void *)(param_1 + (long)(int)(param_5 - 1U) * 8 + 0x4f0), param_2,param_3,param_4);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_filter_row_86c618(0x86c618UL, (void *)static_cast<void (*)(long, undefined8, undefined8, undefined8, int)>(&lift_c_png_read_filter_row));
